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
 protected TextWidget m_CompassLeft;
 protected TextWidget m_CompassHeading;
 protected TextWidget m_CompassRight;
 protected TextWidget m_Elevation;
 protected Widget m_CompassIndex;
 protected Widget m_Bearing;
 protected Widget m_Needle;
 protected Widget m_Crosshair;
 protected Widget m_Shade;
 protected Widget m_PadGuide;
 protected bool m_PadActive;
 protected Widget m_Dim;
 protected Widget m_Hints;
 protected Widget m_KeyGuide;
 protected TextWidget m_ScaleText;
 protected float m_HintTime;
 protected float m_DimLevel;
 protected bool m_Reading;
 protected float m_TouchTime;
 protected const float TAP_TIME = 0.46;
 protected const float LATCH_TIME = 0.055;
 protected TextWidget m_Action;
 protected TextWidget m_Undo;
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
 protected float m_ZoomFactor = 12;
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
   DestroyDisplay();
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
  m_CompassLeft = TextWidget.Cast(m_Root.FindAnyWidget("CompassLeft"));
  m_CompassHeading = TextWidget.Cast(m_Root.FindAnyWidget("CompassHeading"));
  m_CompassRight = TextWidget.Cast(m_Root.FindAnyWidget("CompassRight"));
  m_Elevation = TextWidget.Cast(m_Root.FindAnyWidget("Elevation"));
  m_CompassIndex = m_Root.FindAnyWidget("CompassIndex");
  m_Bearing = m_Root.FindAnyWidget("Bearing");
  m_Needle = m_Root.FindAnyWidget("Needle");
  m_Crosshair = m_Root.FindAnyWidget("CenterCrosshair");
  m_Shade = m_Root.FindAnyWidget("SleepShade");
  m_Action = TextWidget.Cast(m_Root.FindAnyWidget("Action"));
  m_Undo = TextWidget.Cast(m_Root.FindAnyWidget("Undo"));
  m_GPS = TextWidget.Cast(m_Root.FindAnyWidget("GPS"));
  m_Status = TextWidget.Cast(m_Root.FindAnyWidget("Status"));
  m_Title = TextWidget.Cast(m_Root.FindAnyWidget("Title"));
  if (!m_CompassLeft || !m_CompassHeading || !m_CompassRight || !m_Elevation || !m_CompassIndex || !m_Render || !m_Viewport || !m_PlayerMarker || !m_GPS || !m_Status || !m_Title || !m_Bearing || !m_Needle || !m_Shade || !m_Crosshair || !m_Action || !m_Undo)
  {
   DestroyDisplay();
   return false;
  }
  m_Dim = m_Root.FindAnyWidget("Dim");
  m_Hints = m_Root.FindAnyWidget("Hints");
  m_KeyGuide = m_Root.FindAnyWidget("KeyGuide");
  m_ScaleText = TextWidget.Cast(m_Root.FindAnyWidget("ScaleText"));
  m_PadGuide = m_Root.FindAnyWidget("PadGuide");
  if (!m_Dim || !m_Hints || !m_KeyGuide || !m_ScaleText || !m_PadGuide)
  {
   DestroyDisplay();
   return false;
  }
  if (m_Hinge)
  {
   TextWidget tools = TextWidget.Cast(m_KeyGuide.FindAnyWidget("Tools"));
   if (tools)
    tools.SetText("Ctrl+L   Luce           Ctrl+U   Lettura           Ctrl+Pag su/giu   Inclina");
  }
  else
  {
   Widget close = m_KeyGuide.FindAnyWidget("Return");
   if (close)
    close.SetVisible(false);
  }
  m_PadGuide.SetVisible(false);
  m_PadActive = false;
  ConfigurePadGuide(System.GetPlatform() == EPlatform.PS5);
  UpdatePadGuide();
  m_Crosshair.SetVisible(false);
  m_PlayerMarker.SetVisible(false);
  if (!m_Hinge)
   m_Shade.SetOpacity(0);
  m_Render.SetMaxFPS(30);
  m_Render.SetRenderTarget(m_RenderEntity);
  m_Map = SCR_MapEntity.GetMapInstance();
  SCR_MapEntity.GetOnMapOpenComplete().Insert(OnMapReady);
  SCR_MapEntity.GetOnMapClose().Insert(OnMapClosed);
  return true;
 }

 // The game maps the same face-button positions on Xbox and PlayStation.
 protected void ConfigurePadGuide(bool playStation)
 {
  TextWidget axes = TextWidget.Cast(m_PadGuide.FindAnyWidget("PadAxes"));
  TextWidget points = TextWidget.Cast(m_PadGuide.FindAnyWidget("PadPoints"));
  TextWidget nav = TextWidget.Cast(m_PadGuide.FindAnyWidget("PadNavigation"));
  if (!axes || !points || !nav)
   return;
  string shoulder = "RB";
  string navigation = "RB+A  GPS";
  string close = "RB+Y  Chiudi";
  string markers = "RB+X  Punto    RB+B  Annulla";
  if (playStation)
  {
   shoulder = "R1";
   navigation = "R1+Croce  GPS";
   close = "R1+Triangolo  Chiudi";
   markers = "R1+Quadrato  +    R1+Cerchio  -";
  }
  string axesText = "D-pad  Muovi     " + shoulder + "+su/giu  Zoom     " + shoulder + "+L3  Luce";
  if (m_Hinge)
   axesText += "     " + shoulder + "+R3  Leggi     " + shoulder + "+sx/dx  Inclina";
  axes.SetText(axesText);
  if (m_Hinge)
   navigation = navigation + "     " + close;
  points.SetText(markers);
  nav.SetText(navigation);
 }

 protected void UpdatePadGuide()
 {
  if (!m_PadGuide)
   return;
  bool active = GetGame().GetInputManager().GetLastUsedInputDevice() == EInputDeviceType.GAMEPAD;
  if (active == m_PadActive)
   return;
  m_PadActive = active;
  m_PadGuide.SetVisible(active);
  m_KeyGuide.SetVisible(!active);
  m_HintTime = 5;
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

 protected LightHandle m_ScreenLight;
 protected LightHandle m_RightLight;
 protected ref Color m_ScreenTint = new Color(0.74, 0.9, 1, 1);
 protected float m_LastLightLV;

 protected void ReleaseScreenLight()
 {
  if (GetGame() && GetGame().GetWorld())
  {
   BaseWorld world = GetGame().GetWorld();
   if (m_ScreenLight)
    m_ScreenLight.RemoveLight(world);
   if (m_RightLight)
    m_RightLight.RemoveLight(world);
  }
  m_ScreenLight = null;
  m_RightLight = null;
 }

 protected LightHandle UpdateEdgeLight(LightHandle light, BaseWorld world, vector origin, float lv)
 {
  const float radius = 0.098;
  if (!light)
  {
   light = LightHandle.AddStaticLight(world, LightType.POINT, LightFlags.DIFFUSE_ONLY, radius, m_ScreenTint, lv, origin);
   if (light)
    light.SetLensFlareType(world, LightLensFlareType.Disabled);
  }
  else
  {
   light.SetPosition(world, origin);
   if (lv != m_LastLightLV)
    light.Set(world, radius, m_ScreenTint, lv);
  }
  return light;
 }

 protected void UpdateScreenLight()
 {
  if (!m_Root || !m_RenderEntity || m_RenderEntity.IsDeleted() || (m_Hinge && m_HingeAngle <= 12))
  {
   ReleaseScreenLight();
   return;
  }
  BaseWorld world = m_RenderEntity.GetWorld();
  vector panel[4];
  m_RenderEntity.GetWorldTransform(panel);
  vector origin = panel[3] - panel[1] * 0.012 - panel[2] * 0.045;
  float lv = 2.96 - 4.4 * m_DimLevel;
  if (m_Hinge)
   lv -= 8 * (1 - EaseMotion(Math.Clamp((m_HingeAngle - 12) / 46.0, 0, 1)));
  // Spread the glow across the lower edge of the glass.
  vector offset = panel[0] * 0.036;
  m_ScreenLight = UpdateEdgeLight(m_ScreenLight, world, origin - offset, lv);
  m_RightLight = UpdateEdgeLight(m_RightLight, world, origin + offset, lv);
  m_LastLightLV = lv;
 }

 protected void DestroyDisplay()
 {
  ReleaseScreenLight();
  if (!m_Root)
   return;
  SCR_MapEntity.GetOnMapOpenComplete().Remove(OnMapReady);
  SCR_MapEntity.GetOnMapClose().Remove(OnMapClosed);
  ClearPointWidgets();
  if (OwnsMap())
   m_Map.CloseMap();
  m_Ready = false;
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
  m_CompassLeft = null;
  m_CompassHeading = null;
  m_CompassRight = null;
  m_Elevation = null;
  m_CompassIndex = null;
  m_Bearing = null;
  m_Needle = null;
  m_Crosshair = null;
  m_Shade = null;
  m_PadGuide = null;
  m_KeyGuide = null;
  m_ScaleText = null;
  m_Hints = null;
  m_Dim = null;
  m_Action = null;
  m_Undo = null;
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
   // A quick reopen may reuse the map while the hinge is still moving.
   m_Follow = true;
   if (m_Ready)
    CenterOnPlayer();
   ATK_PhoneState.LoadDisplay();
   m_Reading = false;
   m_OpenAngle = ATK_PhoneState.Tilt;
   m_DimLevel = 0.07 + ATK_PhoneState.Light * 0.295;
   m_Dim.SetOpacity(m_DimLevel);
   m_HintTime = 5;
   m_Hints.SetOpacity(1);
   SetEventMask(GetOwner(), EntityEvent.FRAME);
  }
  else
   ATK_PhoneState.SaveDisplay();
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
  // Let the display dim with the lid, but release immediately on menu or unequip.
  if (!enabled && (!m_Active || !m_HingeMoving || !GetGame().GetMenuManager() || GetGame().GetMenuManager().IsAnyMenuOpen()))
  {
   DestroyDisplay();
  }
 }

 protected void StartHingeMotion(float target, bool withHand)
 {
  if (m_TouchTime > 0)
   StopHandReach();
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
  if (withHand)
   StartHandReach();
  m_MotionWithHand = withHand && m_HandPose != null;
  if (!m_MotionWithHand)
   m_MotionTime = 0;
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
  float remaining = HAND_REACH_TIME + LATCH_TIME + m_SwingTime + HAND_RETURN_TIME - m_MotionTime;
  return Math.Clamp(Math.Min(m_MotionTime / HAND_REACH_TIME, remaining / HAND_RETURN_TIME), 0, 1);
 }

 protected float EaseMotion(float t)
 {
  return t * t * t * (10.0 + t * (6.0 * t - 15.0));
 }

 protected void TouchScreen()
 {
  if (!m_Hinge || m_HingeMoving || m_HandPose || !m_Inspect)
   return;
  StartHandReach();
  if (m_HandPose)
   m_TouchTime = TAP_TIME;
 }

 protected void UpdateHandPose()
 {
  if (!m_HandPose)
   return;
  ChimeraCharacter character = m_HandPose.GetCharacter();
  if (!character || character.IsDeleted() || !m_Active || (m_TouchTime <= 0 && (!m_HingeMoving || !m_MotionWithHand)) || !m_Hinge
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
  if (m_TouchTime > 0)
  {
   // Reach in from the left, pause for contact, clear the glass on release.
   fraction = Math.Clamp(Math.Min((TAP_TIME - m_TouchTime) / 0.19, m_TouchTime / 0.21), 0, 1);
   target = transform[3] - transform[0] * 0.084 + transform[1] * 0.047 - transform[2] * 0.032;
  }
  else
  {
   // Move the wrist inwards at the closed latch and back out as the lid rises.
   float latch = 1 - EaseMotion(Math.Clamp(m_HingeAngle / 32.0, 0, 1));
   target = target + (transform[0] * 0.024 + transform[1] * 0.011) * latch;
  }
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
  m_TouchTime = 0;
  m_HandPose.Reset();
  m_HandPose = null;
 }

 protected void AnimateHinge(float timeSlice)
 {
  if (!m_Hinge || !m_HingeMoving)
   return;
  m_MotionTime += timeSlice;
  float start;
  float swing = Math.Max(0.14, m_SwingTime);
  float release;
  if (m_MotionWithHand)
  {
   start = HAND_REACH_TIME + LATCH_TIME;
   swing = m_SwingTime;
   release = HAND_RETURN_TIME;
  }
  float fraction = Math.Clamp((m_MotionTime - start) / swing, 0, 1);
  // Ease past the latch, then brake into the stop without overshooting.
  float bias = 0.18;
  if (m_TargetAngle == 0)
   bias = 0.30;
  float eased = EaseMotion(fraction + bias * fraction * (1.0 - fraction));
  SetHingeAngle(Math.Lerp(m_StartAngle, m_TargetAngle, eased));
  if (m_MotionTime < start + swing + release)
   return;
  m_HingeMoving = false;
  if (m_Inspect && m_TargetAngle != m_OpenAngle)
   StartHingeMotion(m_OpenAngle, false);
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
  m_Reading = false;
  m_OpenAngle = angle;
  ATK_PhoneState.SetDisplay(angle, ATK_PhoneState.Light);
  m_HintTime = 3;
  // Queue changes during the grip so the hand does not jump mid-swing.
  if (!m_HingeMoving || !m_MotionWithHand)
   StartHingeMotion(angle, false);
 }

 protected void ToggleRead()
 {
  if (!m_Hinge || !m_Inspect)
   return;
  m_Reading = !m_Reading;
  m_OpenAngle = ATK_PhoneState.Tilt;
  if (m_Reading)
  {
   // Keep the frame visible and preserve the user's manual tilt.
   if (m_OpenAngle == 95)
    m_OpenAngle = 100;
   else
    m_OpenAngle = 95;
  }
  if (!m_HingeMoving || !m_MotionWithHand)
   StartHingeMotion(m_OpenAngle, false);
  if (m_Reading)
   Feedback("LETTURA");
  else
   Feedback("NORMALE");
 }

 protected void CycleLight()
 {
  if (!m_Inspect)
   return;
  ATK_PhoneState.SetDisplay(ATK_PhoneState.Tilt, (ATK_PhoneState.Light + 1) % 3);
  if (ATK_PhoneState.Light == 2)
   Feedback("NOTTE");
  else if (ATK_PhoneState.Light == 1)
   Feedback("RIDOTTA");
  else
   Feedback("GIORNO");
 }

 protected void TiltMore() { AdjustTilt(5); }
 protected void TiltLess() { AdjustTilt(-5); }

 override void EOnFrame(IEntity owner, float timeSlice)
 {
  bool dimming = m_HingeMoving;
  AnimateHinge(timeSlice);
  UpdateScreenLight();
  if (m_TouchTime > 0)
   m_TouchTime = Math.Max(0, m_TouchTime - timeSlice);
  UpdateHandPose();
  if (m_Shade && dimming)
  {
   float lit = EaseMotion(Math.Clamp((m_HingeAngle - 12) / 46.0, 0, 1));
   m_Shade.SetOpacity(1 - lit);
  }
  if (!m_Inspect)
  {
   if (m_Root && (!m_HingeMoving || m_HingeAngle <= 12 || !m_RenderEntity || m_RenderEntity.IsDeleted() || !GetGame().GetMenuManager() || GetGame().GetMenuManager().IsAnyMenuOpen()))
    DestroyDisplay();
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
  if (m_HintTime > 0)
  {
   m_HintTime = Math.Max(0, m_HintTime - timeSlice);
   m_Hints.SetOpacity(Math.Clamp(m_HintTime / 0.32, 0, 1));
  }
  float dimTarget = 0.07 + ATK_PhoneState.Light * 0.295;
  if (m_DimLevel != dimTarget)
  {
   m_DimLevel += Math.Clamp(dimTarget - m_DimLevel, -timeSlice * 2, timeSlice * 2);
   m_Dim.SetOpacity(m_DimLevel);
  }
  if (m_FeedbackTime > 0)
   m_FeedbackTime -= timeSlice;
  // Follow at frame rate. Keep the text and input guide on their slower timer.
  if (m_Follow && m_Ready && OwnsMap() && m_Map.GetMapWidget())
  {
   vector current = SCR_PlayerController.GetLocalControlledEntity().GetOrigin();
   if (current[0] != m_MapCenter[0] || current[2] != m_MapCenter[2])
   {
    m_MapCenter = current;
    PanToCenter();
    UpdatePointPositions();
   }
  }
  m_Timer += timeSlice;
  if (m_Timer < 0.05)
   return;
  m_Timer = 0;
  UpdatePadGuide();
  if (!OwnsMap())
  {
   m_Ready = false;
   m_Status.SetText("ATTESA");
   TryOpenMap();
   return;
  }
  if (m_Ready && m_Map.GetMapWidget())
   UpdateScreen();
 }

 protected string Compass(int heading)
 {
  if (heading < 23 || heading >= 338) return "N";
  if (heading < 68) return "NE";
  if (heading < 113) return "E";
  if (heading < 158) return "SE";
  if (heading < 203) return "S";
  if (heading < 248) return "SO";
  if (heading < 293) return "O";
  return "NO";
 }

 protected void UpdateScale()
 {
  if (m_ViewWidth <= 0 || m_ViewHeight <= 0)
   return;
  // Measure the 144 layout units of the bar in the actual map projection.
  int left = Math.Round(m_ViewWidth * 0.4);
  int right = left + Math.Round(m_ViewWidth * 144.0 / 1008.0);
  int row = Math.Round(m_ViewHeight * 0.5);
  float x1, z1, x2, z2;
  m_Map.ScreenToWorld(left, row, x1, z1);
  m_Map.ScreenToWorld(right, row, x2, z2);
  int meters = Math.Round(Math.AbsFloat(x2 - x1));
  if (meters > 0)
   m_ScaleText.SetText(string.Format("%1 m", meters));
  else
   m_ScaleText.SetText("");
 }

 protected void UpdateScreen()
 {
  UpdateMapViewport();
  UpdateScale();
  IEntity player = SCR_PlayerController.GetLocalControlledEntity();
  if (player)
  {
   vector p = player.GetOrigin();
   if (m_Follow)
   {
    m_PlayerMarker.SetVisible(true);
    FrameSlot.SetPos(m_PlayerMarker, GetGame().GetWorkspace().DPIUnscale(m_ViewWidth * 0.5) - 28, GetGame().GetWorkspace().DPIUnscale(m_ViewHeight * 0.5) - 28);
   }
   else
    PositionMarker(m_PlayerMarker, p, 28, 28);
   int heading = Math.Round(player.GetAngles()[1]);
   if (heading < 0)
    heading += 360;
   if (heading >= 360)
    heading -= 360;
   float rad = heading * Math.DEG2RAD;
   float dx = 22 * Math.Sin(rad);
   float dy = -22 * Math.Cos(rad);
   FrameSlot.SetPos(m_Bearing, 22 + dx, 22 + dy);
   FrameSlot.SetPos(m_Needle, 25 + dx, 25 + dy);
   // World X/Z in metres, always relative to the wearer even in free pan.
   m_GPS.SetText(string.Format("GR %1   E %2   N %3", SCR_MapEntity.GetGridLabel(p), Math.Round(p[0]), Math.Round(p[2])));
   m_Elevation.SetText(string.Format("%1 m", Math.Round(p[1])));
   m_CompassLeft.SetText(Compass((heading + 315) % 360));
   m_CompassRight.SetText(Compass((heading + 45) % 360));
   string azimuth = heading.ToString();
   if (heading < 10)
    azimuth = "00" + azimuth;
   else if (heading < 100)
    azimuth = "0" + azimuth;
   m_CompassHeading.SetText(string.Format("%1  %2°", Compass(heading), azimuth));
   // Offset from the nearest 45 degree sector, including the north crossing.
   int offset = (heading + 22) % 45 - 22;
   FrameSlot.SetPos(m_CompassIndex, 731 + offset * 2, 113);
  }
  if (m_Points.Count() != ATK_PhoneState.Points.Count())
   RefreshPoints();
  UpdatePointPositions();
  m_Crosshair.SetVisible(!m_Follow);
  if (m_Follow)
   m_Action.SetText("Frecce   Muovi");
  else
   m_Action.SetText("Ctrl+G   GPS");
  if (ATK_PhoneState.Points.IsEmpty())
   m_Undo.SetText("Invio   Punto");
  else
   m_Undo.SetText("Invio +   Back -");
  string mode = "LIBERA";
  if (m_Follow)
   mode = "GPS";
  m_Title.SetText("ATAK   " + mode);
  if (m_FeedbackTime > 0)
   m_Status.SetText(m_Feedback);
  else if (m_Hinge)
   m_Status.SetText(string.Format("%1/32     %2°", ATK_PhoneState.Points.Count(), Math.Round(m_HingeAngle)));
  else
   m_Status.SetText(string.Format("PUNTI  %1/32", ATK_PhoneState.Points.Count()));
 }

 protected void Feedback(string message)
 {
  m_HintTime = 3;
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
  if (m_Map.GetCurrentZoom() != zoom)
   m_Map.SetZoom(zoom, true);
  PanToCenter();
 }

 protected void PanToCenter()
 {
  // Enfusion stores pan as whole layout pixels. Round once after converting
  // the world delta, so subpixel movement accumulates without a directional bias.
  float x, z;
  m_Map.GetMapCenterWorldPosition(x, z);
  vector pan = m_Map.GetCurrentPan();
  float zoom = m_Map.GetCurrentZoom();
  int px = Math.Round(GetGame().GetWorkspace().DPIUnscale(pan[0] + (x - m_MapCenter[0]) * zoom));
  int py = Math.Round(GetGame().GetWorkspace().DPIUnscale(pan[1] + (m_MapCenter[2] - z) * zoom));
  if (px != Math.Round(GetGame().GetWorkspace().DPIUnscale(pan[0])) || py != Math.Round(GetGame().GetWorkspace().DPIUnscale(pan[1])))
   m_Map.SetPan(px, py, false, false);
 }

 protected void UpdatePointPositions()
 {
  int count = Math.Min(m_Points.Count(), ATK_PhoneState.Points.Count());
  for (int i = 0; i < count; i++)
   PositionMarker(m_Points[i], ATK_PhoneState.Points[i], 13, 21);
 }

 protected void PositionMarker(Widget marker, vector position, float anchorX, float anchorY)
 {
  int x, y;
  m_Map.WorldToScreen(position[0], position[2], x, y, true);
  bool visible = x >= 0 && x < m_ViewWidth && y >= 0 && y < m_ViewHeight;
  marker.SetVisible(visible);
  if (visible)
   FrameSlot.SetPos(marker, GetGame().GetWorkspace().DPIUnscale(x) - anchorX, GetGame().GetWorkspace().DPIUnscale(y) - anchorY);
 }

 protected void ClearPointWidgets()
 {
  foreach (Widget point : m_Points)
   if (point)
    point.RemoveFromHierarchy();
  m_Points.Clear();
 }

 protected void RefreshPoints()
 {
  ClearPointWidgets();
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
  m_HintTime = Math.Max(3, m_HintTime);
  m_Follow = true;
  m_MapCenter = player.GetOrigin();
  ApplyMapView();
 }

 protected void Pan(float x, float z)
 {
  if (!m_Ready || !OwnsMap())
   return;
  m_HintTime = 3;
  m_Follow = false;
  float step = m_ViewWidth * 0.06 / Math.Max(0.001, m_Map.GetCurrentZoom());
  m_MapCenter[0] = Math.Clamp(m_MapCenter[0] + x * step, 0, m_Map.GetMapSizeX());
  m_MapCenter[2] = Math.Clamp(m_MapCenter[2] + z * step, 0, m_Map.GetMapSizeY());
  ApplyMapView();
 }

 protected void ChangeZoom(float multiplier)
 {
  if (!m_Ready || !OwnsMap())
   return;
  m_HintTime = 3;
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
  IEntity player = SCR_PlayerController.GetLocalControlledEntity();
  if (m_Follow && player)
  {
   vector here = player.GetOrigin();
   x = here[0];
   z = here[2];
  }
  else
   m_Map.GetMapCenterWorldPosition(x, z);
  ATK_PhoneState.Points.Insert(Vector(x, GetGame().GetWorld().GetSurfaceY(x, z), z));
  TouchScreen();
  Feedback(string.Format("P%1 SALVATO", ATK_PhoneState.Points.Count()));
  RefreshPoints();
 }

 protected void UndoPoint()
 {
  if (!m_Ready || !OwnsMap())
   return;
  if (ATK_PhoneState.Points.IsEmpty())
  {
   Feedback("VUOTO");
   return;
  }
  TouchScreen();
  Feedback(string.Format("P%1 TOLTO", ATK_PhoneState.Points.Count()));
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
   input.AddActionListener("ATK_Light", EActionTrigger.DOWN, CycleLight);
   input.AddActionListener("ATK_Read", EActionTrigger.DOWN, ToggleRead);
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
   input.RemoveActionListener("ATK_Light", EActionTrigger.DOWN, CycleLight);
   input.RemoveActionListener("ATK_Read", EActionTrigger.DOWN, ToggleRead);
  }
  m_Listening = add;
 }

 override void OnDelete(IEntity owner)
 {
  if (System.IsConsoleApp() || !GetGame())
   return;
  GetGame().GetCallqueue().Remove(SetInspect);
  if (m_Inspect)
   ATK_PhoneState.SaveDisplay();
  StopHandReach();
  m_Inspect = false;
  SetListeners(false);
  DestroyDisplay();
 }
}
