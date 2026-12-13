[ComponentEditorProps(category: "GameScripted/ATAK", description: "Live map on the physical phone display")]
class ATK_PhoneDisplayComponentClass : ScriptComponentClass { }

class ATK_PhoneDisplayComponent : ScriptComponent
{
 protected const float HAND_REACH_TIME = 0.20;
 protected const float HINGE_SWING_TIME = 0.36;
 protected const float HAND_RETURN_TIME = 0.21;
 protected float m_SwingTime;
 protected float m_FeedbackTime;
 protected string m_Feedback;
 protected const float MIN_OPEN_ANGLE = 65;
 protected const float MAX_OPEN_ANGLE = 105;

 protected Widget m_Root;
 protected RTTextureWidget m_Render;
 protected Widget m_Viewport;
 protected Widget m_PlayerMarker;
 protected TextWidget m_GPS;
 protected TextWidget m_Status;
 protected TextWidget m_Title;
 protected SCR_MapEntity m_Map;
 protected ref array<Widget> m_Points = {};
 protected EntitySlotInfo m_Hinge;
 protected IEntity m_RenderEntity;
 protected bool m_Active;
 protected bool m_Inspect;
 protected bool m_Follow = true;
 protected bool m_Ready;
 protected bool m_Listening;
 protected float m_Timer;
 protected float m_OpenAngle = 90;
 protected float m_HingeAngle;
 protected float m_StartAngle;
 protected float m_TargetAngle;
 protected float m_MotionTime;
 protected bool m_HingeMoving;
 protected bool m_MotionWithHand;
 protected ref ATK_PhoneHandPose m_HandPose;
 protected float m_ViewWidth;
 protected float m_ViewHeight;
 protected float m_ZoomFactor = 8;
 protected vector m_MapCenter;

 bool IsInspecting() { return m_Inspect; }

 void SetActive(bool active)
 {
  if (System.IsConsoleApp() || m_Active == active)
   return;
  m_Active = active;
  if (!active)
  {
   SetInspect(false);
   StopHandReach();
   if (m_Hinge)
    SetHingeAngle(0);
   m_HingeMoving = false;
   ClearEventMask(GetOwner(), EntityEvent.FRAME);
  }
 }

 protected bool CreateDisplay()
 {
  if (m_Root)
   return true;
  m_Root = GetGame().GetWorkspace().CreateWidgets("{A7A3000000000001}UI/Layouts/ATAK/PhoneScreen.layout");
  if (!m_Root)
   return false;
  m_Render = RTTextureWidget.Cast(m_Root.FindAnyWidget("PhoneRT"));
  m_Viewport = m_Root.FindAnyWidget("MapViewport");
  m_PlayerMarker = m_Root.FindAnyWidget("PlayerPosition");
  m_GPS = TextWidget.Cast(m_Root.FindAnyWidget("GPS"));
  m_Status = TextWidget.Cast(m_Root.FindAnyWidget("Status"));
  m_Title = TextWidget.Cast(m_Root.FindAnyWidget("Title"));
  if (!m_Render || !m_Viewport || !m_PlayerMarker || !m_GPS || !m_Status || !m_Title)
  {
   DestroyDisplay();
   return false;
  }
  m_Render.SetMaxFPS(20);
  m_Render.SetRenderTarget(m_RenderEntity);
  m_Map = SCR_MapEntity.GetMapInstance();
  SCR_MapEntity.GetOnMapOpenComplete().Insert(OnMapReady);
  SCR_MapEntity.GetOnMapClose().Insert(OnMapClosed);
  return true;
 }

 protected bool OwnsMap()
 {
  return m_Map && m_Map.IsOpen() && m_Map.GetMapConfig() && m_Map.GetMapConfig().RootWidgetRef == m_Viewport;
 }

 protected void TryOpenMap()
 {
  if (!m_Map)
   m_Map = SCR_MapEntity.GetMapInstance();
  if (!m_Map || m_Map.IsOpen() || GetGame().GetMenuManager().IsAnyMenuOpen())
   return;
  MapConfiguration config = m_Map.SetupMapConfig(EMapEntityMode.ATK_PHONE, "{A7A1000000000002}Configs/ATAK/PhoneMap.conf", m_Viewport);
  if (config)
   m_Map.OpenMap(config);
 }

 protected void OnMapReady(MapConfiguration config)
 {
  if (!m_Inspect || !m_Viewport || !config || config.RootWidgetRef != m_Viewport || !m_Map || !m_Map.GetMapWidget())
   return;
  m_Ready = true;
  m_Map.GetMapWidget().GetScreenSize(m_ViewWidth, m_ViewHeight);
  CenterOnPlayer();
  RefreshPoints();
 }

 protected void OnMapClosed(MapConfiguration config)
 {
  if (config && config.RootWidgetRef == m_Viewport)
   m_Ready = false;
 }

 protected void DestroyDisplay()
 {
  if (!m_Root)
   return;
  SCR_MapEntity.GetOnMapOpenComplete().Remove(OnMapReady);
  SCR_MapEntity.GetOnMapClose().Remove(OnMapClosed);
  if (OwnsMap())
   m_Map.CloseMap();
  m_Ready = false;
  m_Points.Clear();
  // Detach before removing the widget hierarchy, as required by RTTextureWidget.
  if (m_Render && m_RenderEntity && !m_RenderEntity.IsDeleted())
   m_Render.RemoveRenderTarget(m_RenderEntity);
  m_Render = null;
  if (m_Root)
   m_Root.RemoveFromHierarchy();
  m_Root = null;
  m_Viewport = null;
  m_GPS = null;
  m_PlayerMarker = null;
  m_Status = null;
  m_Title = null;
  m_Map = null;
  m_RenderEntity = null;
 }

 void SetInspect(bool enabled, bool mounted = true)
 {
  if (System.IsConsoleApp() || enabled == m_Inspect || (enabled && !m_Active))
   return;
  if (enabled && (!GetGame().GetWorkspace() || !GetGame().GetInputManager() || !GetGame().GetMenuManager() || !SCR_PlayerController.GetLocalControlledEntity()))
   return;
  if (enabled && GetGame().GetMenuManager().IsAnyMenuOpen())
   return;
  if (enabled)
  {
   m_RenderEntity = GetOwner();
   if (mounted)
   {
    SlotManagerComponent slots = SlotManagerComponent.Cast(GetOwner().FindComponent(SlotManagerComponent));
    if (!slots)
     return;
    m_Hinge = slots.GetSlotByName("PhoneHinge");
    if (!m_Hinge)
     return;
    m_RenderEntity = m_Hinge.GetAttachedEntity();
   }
   if (!m_RenderEntity)
   {
    Print("ATK: missing phone panel on the hinge", LogLevel.WARNING);
    return;
   }
   if (!CreateDisplay())
    return;
   SetEventMask(GetOwner(), EntityEvent.FRAME);
  }
  m_Inspect = enabled;
  m_FeedbackTime = 0;
  if (m_Hinge)
  {
   if (enabled)
    StartHingeMotion(m_OpenAngle, true);
   else
    StartHingeMotion(0, m_Active);
  }
  SetListeners(enabled);
  if (!enabled)
  {
   DestroyDisplay();
  }
 }

 protected void StartHingeMotion(float target, bool withHand)
 {
  float resume = 0;
  if (withHand && m_HingeMoving && m_MotionWithHand && m_HandPose)
   resume = HandPhase() * HAND_REACH_TIME;
  m_StartAngle = m_HingeAngle;
  m_TargetAngle = target;
  m_MotionTime = resume;
  m_SwingTime = HINGE_SWING_TIME * Math.Clamp(Math.AbsFloat(target - m_StartAngle) / 90.0, 0.34, 1.12);
  if (target == 0)
   m_SwingTime *= 0.88;
  m_HingeMoving = true;
  m_MotionWithHand = withHand;
  if (withHand)
   StartHandReach();
 }

 protected void StartHandReach()
 {
  ChimeraCharacter character = ChimeraCharacter.Cast(SCR_PlayerController.GetLocalControlledEntity());
  if (!character || GetOwner().GetRootParent() != character)
   return;
  CharacterAnimationComponent animation = character.GetAnimationComponent();
  if (!animation || animation.IsRagdollActive() || animation.IsWeaponRaisedTag() || animation.IsWeaponADSTag())
   return;
  CharacterCommandHandlerComponent commandHandler = animation.GetCommandHandler();
  if (!commandHandler || !commandHandler.GetCommandMove())
   return;
  SCR_GadgetManagerComponent gadgets = SCR_GadgetManagerComponent.Cast(character.FindComponent(SCR_GadgetManagerComponent));
  if (gadgets && gadgets.GetHeldGadget())
   return;
  if (!m_HandPose)
   m_HandPose = new ATK_PhoneHandPose(character);
 }

 protected float HandPhase()
 {
  float remaining = HAND_REACH_TIME + m_SwingTime + HAND_RETURN_TIME - m_MotionTime;
  return Math.Clamp(Math.Min(m_MotionTime / HAND_REACH_TIME, remaining / HAND_RETURN_TIME), 0, 1);
 }

 protected float EaseMotion(float t)
 {
  return t * t * t * (10.0 + t * (6.0 * t - 15.0));
 }

 protected void UpdateHandPose()
 {
  if (!m_HandPose)
   return;
  ChimeraCharacter character = m_HandPose.GetCharacter();
  if (!character || character.IsDeleted() || !m_Active || !m_HingeMoving || !m_MotionWithHand || !m_Hinge
   || character != SCR_PlayerController.GetLocalControlledEntity() || GetOwner().GetRootParent() != character)
  {
   StopHandReach();
   return;
  }
  IEntity panel = m_Hinge.GetAttachedEntity();
  CharacterAnimationComponent animation = character.GetAnimationComponent();
  if (!panel || !animation || animation.IsRagdollActive() || animation.IsWeaponRaisedTag() || animation.IsWeaponADSTag())
  {
   StopHandReach();
   return;
  }

  vector transform[4];
  panel.GetWorldTransform(transform);
  // Keep the wrist just beyond the top left grip, clear of the display.
  vector target = transform[3] - transform[0] * 0.128 + transform[1] * 0.061 - transform[2] * 0.013;
  float fraction = HandPhase();
  // Approach around the bezel, returning to the exact grip during rotation.
  float arc = 4.0 * fraction * (1.0 - fraction);
  target = target + (transform[2] * 0.022 - transform[0] * 0.012) * arc;
  if (!m_HandPose.Update(target, EaseMotion(fraction)))
   StopHandReach();
 }

 protected void StopHandReach()
 {
  if (!m_HandPose)
   return;
  m_HandPose.Reset();
  m_HandPose = null;
 }

 protected void AnimateHinge(float timeSlice)
 {
  if (!m_Hinge || !m_HingeMoving)
   return;
  m_MotionTime += timeSlice;
  float start;
  float swing = 0.16;
  float release;
  if (m_MotionWithHand)
  {
   start = HAND_REACH_TIME;
   swing = m_SwingTime;
   release = HAND_RETURN_TIME;
  }
  float fraction = Math.Clamp((m_MotionTime - start) / swing, 0, 1);
  float eased = EaseMotion(fraction);
  SetHingeAngle(Math.Lerp(m_StartAngle, m_TargetAngle, eased));
  if (m_MotionTime < start + swing + release)
   return;
  m_HingeMoving = false;
 }


 protected void SetHingeAngle(float degrees)
 {
  if (degrees == m_HingeAngle)
   return;
  m_HingeAngle = degrees;
  float angle = degrees * Math.DEG2RAD;
  float sine = Math.Sin(angle);
  float cosine = Math.Cos(angle);
  vector rotation[4];
  rotation[0] = "1 0 0";
  rotation[1] = Vector(0, cosine, sine);
  rotation[2] = Vector(0, -sine, cosine);
  rotation[3] = vector.Zero;
  m_Hinge.SetAdditiveTransformLS(rotation);
 }

 protected void AdjustTilt(float change)
 {
  if (!m_Hinge || !m_Inspect)
   return;
  float angle = Math.Clamp(m_OpenAngle + change, MIN_OPEN_ANGLE, MAX_OPEN_ANGLE);
  if (angle == m_OpenAngle)
   return;
  m_OpenAngle = angle;
  if (m_HingeMoving && m_MotionWithHand && m_MotionTime < HAND_REACH_TIME + m_SwingTime)
   m_TargetAngle = angle;
  else
   StartHingeMotion(angle, false);
 }

 protected void TiltMore() { AdjustTilt(5); }
 protected void TiltLess() { AdjustTilt(-5); }

 override void EOnFrame(IEntity owner, float timeSlice)
 {
  AnimateHinge(timeSlice);
  UpdateHandPose();
  if (!m_Inspect)
  {
   if (!m_HingeMoving)
    ClearEventMask(owner, EntityEvent.FRAME);
   return;
  }
  if (!m_RenderEntity || m_RenderEntity.IsDeleted() || !GetGame().GetInputManager() || !GetGame().GetMenuManager() || !SCR_PlayerController.GetLocalControlledEntity() || GetGame().GetMenuManager().IsAnyMenuOpen())
  {
   SetInspect(false);
   return;
  }
  GetGame().GetInputManager().ActivateContext("ATK_ScreenContext");
  if (m_FeedbackTime > 0)
   m_FeedbackTime -= timeSlice;
  m_Timer += timeSlice;
  if (m_Timer < 0.1)
   return;
  m_Timer = 0;
  if (!OwnsMap())
  {
   m_Ready = false;
   m_Status.SetText("MAPPA IN USO");
   TryOpenMap();
   return;
  }
  if (m_Ready)
   UpdateScreen();
 }

 protected void UpdateScreen()
 {
  UpdateMapViewport();
  IEntity player = SCR_PlayerController.GetLocalControlledEntity();
  if (player)
  {
   vector p = player.GetOrigin();
   if (m_Follow && vector.DistanceSq(p, m_MapCenter) > 0.1)
   {
    m_MapCenter = p;
    ApplyMapView();
   }
   PositionMarker(m_PlayerMarker, p);
   int heading = Math.Round(player.GetAngles()[0]);
   if (heading < 0)
    heading += 360;
   if (heading >= 360)
    heading -= 360;
   m_GPS.SetText(string.Format("GR %1     %2 m     HDG %3Â°", SCR_MapEntity.GetGridLabel(p), Math.Round(p[1]), heading));
  }
  if (m_Points.Count() != ATK_PhoneState.Points.Count())
   RefreshPoints();
  for (int i = 0; i < m_Points.Count(); i++)
   PositionMarker(m_Points[i], ATK_PhoneState.Points[i]);
  string mode = "LIBERA";
  if (m_Follow)
   mode = "GPS";
  m_Title.SetText("ATAK  /  " + mode);
  if (m_FeedbackTime > 0)
   m_Status.SetText(m_Feedback);
  else if (m_Hinge)
   m_Status.SetText(string.Format("%1/32     %2Â°", ATK_PhoneState.Points.Count(), Math.Round(m_HingeAngle)));
  else
   m_Status.SetText(string.Format("PUNTI  %1/32", ATK_PhoneState.Points.Count()));
 }

 protected void Feedback(string message)
 {
  m_Feedback = message;
  m_FeedbackTime = 1.25;
 }

 protected void UpdateMapViewport()
 {
  float width, height;
  m_Map.GetMapWidget().GetScreenSize(width, height);
  if (width <= 0 || height <= 0 || (Math.AbsFloat(width - m_ViewWidth) < 0.5 && Math.AbsFloat(height - m_ViewHeight) < 0.5))
   return;
  m_ViewWidth = width;
  m_ViewHeight = height;
  // Enfusion's own resize uses the old pan pixels with the new viewport.
  // Restore our center in world coordinates and keep the zoom relative to the screen.
  m_Map.UpdateZoomBounds();
  ApplyMapView();
 }

 protected void ApplyMapView()
 {
  float zoom = Math.Clamp(m_Map.GetMinZoom() * m_ZoomFactor, m_Map.GetMinZoom(), m_Map.GetMaxZoom());
  m_Map.ZoomPanSmooth(zoom, m_MapCenter[0], m_MapCenter[2], 0.1);
 }

 protected void PositionMarker(Widget marker, vector position)
 {
  int x, y;
  m_Map.WorldToScreen(position[0], position[2], x, y, true);
  float width, height;
  m_Map.GetMapWidget().GetScreenSize(width, height);
  marker.SetVisible(x >= 0 && x < width && y >= 0 && y < height);
  FrameSlot.SetPos(marker, GetGame().GetWorkspace().DPIUnscale(x) - 10, GetGame().GetWorkspace().DPIUnscale(y) - 10);
 }

 protected void RefreshPoints()
 {
  foreach (Widget point : m_Points)
   point.RemoveFromHierarchy();
  m_Points.Clear();
  foreach (int index, vector p : ATK_PhoneState.Points)
  {
   Widget marker = GetGame().GetWorkspace().CreateWidgets("{A7A1000000000003}UI/Layouts/ATAK/Point.layout", m_Viewport);
   if (!marker)
    continue;
   TextWidget text = TextWidget.Cast(marker.FindAnyWidget("PointText"));
   if (text)
    text.SetText(string.Format("P%1", index + 1));
   m_Points.Insert(marker);
  }
 }

 void CenterOnPlayer()
 {
  IEntity player = SCR_PlayerController.GetLocalControlledEntity();
  if (!m_Ready || !OwnsMap() || !player)
   return;
  m_Follow = true;
  m_MapCenter = player.GetOrigin();
  ApplyMapView();
 }

 protected void Pan(float x, float z)
 {
  if (!m_Ready || !OwnsMap())
   return;
  m_Follow = false;
  float step = m_ViewWidth * 0.08 / Math.Max(0.001, m_Map.GetCurrentZoom());
  m_MapCenter[0] = Math.Clamp(m_MapCenter[0] + x * step, 0, m_Map.GetMapSizeX());
  m_MapCenter[2] = Math.Clamp(m_MapCenter[2] + z * step, 0, m_Map.GetMapSizeY());
  ApplyMapView();
 }

 protected void ChangeZoom(float multiplier)
 {
  if (!m_Ready || !OwnsMap())
   return;
  float maxFactor = m_Map.GetMaxZoom() / Math.Max(0.001, m_Map.GetMinZoom());
  m_ZoomFactor = Math.Clamp(m_ZoomFactor * multiplier, 1, maxFactor);
  ApplyMapView();
 }

 protected void ZoomIn() { ChangeZoom(1.4); }
 protected void ZoomOut() { ChangeZoom(1 / 1.4); }
 protected void North() { Pan(0, 1); }
 protected void South() { Pan(0, -1); }
 protected void West() { Pan(-1, 0); }
 protected void East() { Pan(1, 0); }

 protected void AddPoint()
 {
  if (!m_Ready || !OwnsMap())
   return;
  if (ATK_PhoneState.Points.Count() >= 32)
  {
   Feedback("LIMITE 32");
   return;
  }
  float x, z;
  m_Map.GetMapCenterWorldPosition(x, z);
  ATK_PhoneState.Points.Insert(Vector(x, GetGame().GetWorld().GetSurfaceY(x, z), z));
  Feedback(string.Format("P%1 SALVATO", ATK_PhoneState.Points.Count()));
  RefreshPoints();
 }

 protected void UndoPoint()
 {
  if (!m_Ready || !OwnsMap())
   return;
  if (ATK_PhoneState.Points.IsEmpty())
  {
   Feedback("NESSUN PUNTO");
   return;
  }
  Feedback(string.Format("P%1 RIMOSSO", ATK_PhoneState.Points.Count()));
  ATK_PhoneState.Points.Remove(ATK_PhoneState.Points.Count() - 1);
  RefreshPoints();
 }

 protected void SetListeners(bool add)
 {
  if (m_Listening == add || !GetGame() || !GetGame().GetInputManager())
   return;
  InputManager input = GetGame().GetInputManager();
  if (add)
  {
   input.AddActionListener("ATK_ZoomIn", EActionTrigger.DOWN, ZoomIn);
   input.AddActionListener("ATK_ZoomOut", EActionTrigger.DOWN, ZoomOut);
   input.AddActionListener("ATK_GPS", EActionTrigger.DOWN, CenterOnPlayer);
   input.AddActionListener("ATK_AddPoint", EActionTrigger.DOWN, AddPoint);
   input.AddActionListener("ATK_UndoPoint", EActionTrigger.DOWN, UndoPoint);
   input.AddActionListener("ATK_North", EActionTrigger.DOWN, North);
   input.AddActionListener("ATK_South", EActionTrigger.DOWN, South);
   input.AddActionListener("ATK_West", EActionTrigger.DOWN, West);
   input.AddActionListener("ATK_East", EActionTrigger.DOWN, East);
   input.AddActionListener("ATK_TiltMore", EActionTrigger.DOWN, TiltMore);
   input.AddActionListener("ATK_TiltLess", EActionTrigger.DOWN, TiltLess);
  }
  else
  {
   input.RemoveActionListener("ATK_ZoomIn", EActionTrigger.DOWN, ZoomIn);
   input.RemoveActionListener("ATK_ZoomOut", EActionTrigger.DOWN, ZoomOut);
   input.RemoveActionListener("ATK_GPS", EActionTrigger.DOWN, CenterOnPlayer);
   input.RemoveActionListener("ATK_AddPoint", EActionTrigger.DOWN, AddPoint);
   input.RemoveActionListener("ATK_UndoPoint", EActionTrigger.DOWN, UndoPoint);
   input.RemoveActionListener("ATK_North", EActionTrigger.DOWN, North);
   input.RemoveActionListener("ATK_South", EActionTrigger.DOWN, South);
   input.RemoveActionListener("ATK_West", EActionTrigger.DOWN, West);
   input.RemoveActionListener("ATK_East", EActionTrigger.DOWN, East);
   input.RemoveActionListener("ATK_TiltMore", EActionTrigger.DOWN, TiltMore);
   input.RemoveActionListener("ATK_TiltLess", EActionTrigger.DOWN, TiltLess);
  }
  m_Listening = add;
 }

 override void OnDelete(IEntity owner)
 {
  if (System.IsConsoleApp() || !GetGame())
   return;
  GetGame().GetCallqueue().Remove(SetInspect);
  StopHandReach();
  m_Inspect = false;
  SetListeners(false);
  DestroyDisplay();
 }
}

