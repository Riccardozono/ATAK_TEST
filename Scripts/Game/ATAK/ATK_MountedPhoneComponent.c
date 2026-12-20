[EntityEditorProps(category: "GameScripted/ATAK", description: "Phone retained on the carrier front mount")]
class ATK_MountedPhoneComponentClass : ScriptComponentClass { }

class ATK_MountedPhoneComponent : ScriptComponent
{
 protected static ATK_MountedPhoneComponent s_LocalPhone;
 protected InventoryItemComponent m_Item;
 protected ATK_PhoneDisplayComponent m_Display;
 protected IEntity m_FallbackCarrier;
 protected IEntity m_FallbackVisual;
 [Attribute("{A7A5000000000001}Prefabs/Items/ATAK/ATK_ChestMountVisual.et", UIWidgets.ResourceNamePicker, "Carrier mount without a patch slot", "et")]
 protected ResourceName m_sFallbackModel;
 protected bool m_Listening;
 protected float m_IdleCheck;

 override void OnPostInit(IEntity owner)
 {
  m_Item = InventoryItemComponent.Cast(owner.FindComponent(InventoryItemComponent));
  if (!System.IsConsoleApp() && m_Item)
   SetEventMask(owner, EntityEvent.FRAME);
 }

 static bool IsFrontPatchSlot(InventoryStorageSlot slot)
 {
  if (!slot || !RHS_ClothNodeStorageComponent.Cast(slot.GetStorage()))
   return false;
  string name = slot.GetSourceName();
  return name == "ChestVelcro" || name == "TopChestVelctro";
 }

 static bool HasFrontPatchSlot(IEntity carrier)
 {
  if (!carrier)
   return false;
  RHS_ClothNodeStorageComponent storage = RHS_ClothNodeStorageComponent.Cast(carrier.FindComponent(RHS_ClothNodeStorageComponent));
  if (!storage)
   return false;
  for (int i = 0; i < storage.GetSlotsCount(); i++)
  {
   RHS_LoadoutSlotInfo slot = RHS_LoadoutSlotInfo.Cast(storage.GetSlot(i));
   if (IsFrontPatchSlot(slot) && slot.IsEnabled(true) && slot.GetAreaType())
   {
    typename phoneArea = RHS_LoadoutMediumVelcroSlotArea;
    if (phoneArea.IsInherited(slot.GetAreaType().Type()))
     return true;
   }
  }
  return false;
 }

 static IEntity GetWornCarrier(IEntity player)
 {
  if (!player)
   return null;
  EquipedLoadoutStorageComponent storage = EquipedLoadoutStorageComponent.Cast(player.FindComponent(EquipedLoadoutStorageComponent));
  if (!storage)
   return null;
  IEntity carrier = storage.GetClothFromArea(LoadoutArmoredVestSlotArea);
  if (carrier)
   return carrier;
  return storage.GetClothFromArea(LoadoutVestArea);
 }

 protected bool IsCarriedBy(IEntity player)
 {
  if (!player || !m_Item)
   return false;
  InventoryStorageSlot slot = m_Item.GetParentSlot();
  if (!slot || !slot.GetStorage())
   return false;
  IEntity storageOwner = slot.GetStorage().GetOwner();
  return storageOwner && (storageOwner == player || storageOwner.GetRootParent() == player);
 }

 bool CanMountWithoutPatch(IEntity player)
 {
  if (!IsCarriedBy(player) || IsFrontPatchSlot(m_Item.GetParentSlot()) || m_FallbackVisual)
   return false;
  if (s_LocalPhone && s_LocalPhone != this && s_LocalPhone.IsWornByLocalPlayer())
   return false;
  IEntity carrier = GetWornCarrier(player);
  return carrier && !HasFrontPatchSlot(carrier);
 }

 bool MountWithoutPatch(IEntity player)
 {
  if (player != SCR_PlayerController.GetLocalControlledEntity() || !CanMountWithoutPatch(player))
   return false;

  Animation animation = player.GetAnimation();
  if (!animation)
   return false;
  TNodeId spine = animation.GetBoneIndex("Spine5");
  vector bone[4];
  if (!animation.GetBoneMatrix(spine, bone))
   return false;

  Resource model = Resource.Load(m_sFallbackModel);
  if (!model || !model.IsValid())
   return false;
  EntitySpawnParams params = new EntitySpawnParams();
  params.TransformMode = ETransformMode.WORLD;
  player.GetWorldTransform(params.Transform);
  IEntity visual = GetGame().SpawnEntityPrefabLocal(model, player.GetWorld(), params);
  if (!visual)
   return false;

  player.AddChild(visual, spine);
  BaseLoadoutManagerComponent loadout = BaseLoadoutManagerComponent.Cast(player.FindComponent(BaseLoadoutManagerComponent));
  float depth;
  if (loadout)
   depth = loadout.GetClothesOffsetFront();
  vector transform[4];
  Math3D.AnglesToMatrix("0 0 0", transform);
  transform[3] = Vector(-0.016, 0.291, 0.076 + depth);
  m_FallbackCarrier = GetWornCarrier(player);
  if (m_FallbackCarrier && m_FallbackCarrier.GetPrefabData())
  {
   string vest = m_FallbackCarrier.GetPrefabData().GetPrefabName();
   if (vest.Contains("/Vest_Ratnik_6B45/") || vest.Contains("/Vest_Ratnik3K_6B48/") || vest.Contains("/Vest_Bagari/"))
   {
    transform[0] = "0.9 0 0";
    transform[1] = "0 0.891 -0.127";
    transform[2] = "0 0.127 0.891";
    transform[3] = "0.004 0.238 0.158";
    if (vest.Contains("/Vest_Bagari/"))
     transform[3] = "0.004 0.245 0.164";
   }
  }
  visual.SetLocalTransform(transform);
  m_FallbackVisual = visual;
  return true;
 }

 bool CanUnmountWithoutPatch(IEntity player)
 {
  return m_FallbackVisual && IsCarriedBy(player);
 }

 void UnmountWithoutPatch()
 {
  if (!m_FallbackVisual)
   return;
  if (m_Display && m_Display.GetOwner() == m_FallbackVisual)
  {
   m_Display.SetActive(false);
   m_Display = null;
  }
  SCR_EntityHelper.DeleteEntityAndChildren(m_FallbackVisual);
  m_FallbackVisual = null;
  m_FallbackCarrier = null;
 }

 bool IsWornByLocalPlayer()
 {
  IEntity player = SCR_PlayerController.GetLocalControlledEntity();
  if (!IsCarriedBy(player))
   return false;
  CharacterControllerComponent controller = CharacterControllerComponent.Cast(player.FindComponent(CharacterControllerComponent));
  if (!controller || controller.GetLifeState() != ECharacterLifeState.ALIVE)
   return false;

  InventoryStorageSlot slot = m_Item.GetParentSlot();
  if (IsFrontPatchSlot(slot))
  {
   IEntity carrier = slot.GetStorage().GetOwner();
   EquipedLoadoutStorageComponent equipped = EquipedLoadoutStorageComponent.Cast(player.FindComponent(EquipedLoadoutStorageComponent));
   return equipped && (carrier == equipped.GetClothFromArea(LoadoutArmoredVestSlotArea) || carrier == equipped.GetClothFromArea(LoadoutVestArea));
  }
  return m_FallbackVisual && m_FallbackCarrier == GetWornCarrier(player);
 }

 protected void FitPatchMount(IEntity item, InventoryStorageSlot slot)
 {
  if (!IsFrontPatchSlot(slot))
   return;
  IEntity carrier = slot.GetStorage().GetOwner();
  if (!carrier || !carrier.GetPrefabData())
   return;
  string prefab = carrier.GetPrefabData().GetPrefabName();
  string slotName = slot.GetSourceName();
  vector stockOffset;
  vector phoneOffset;
  if (slotName == "ChestVelcro" && (prefab.Contains("/Vest_JPC/") || prefab.Contains("/Vest_Shaw_ARC/")))
  {
   stockOffset = "0.0009 0.2004 0.1423";
   // Seat the backplate on the JPC chest panel above the binoculars.
   phoneOffset = Vector(0.004, 0.237, 0.138);
   if (prefab.Contains("/Vest_Shaw_ARC/"))
    phoneOffset = "0.004 0.242 0.156";
  }
  else if (slotName == "TopChestVelctro" && prefab.Contains("Prefabs/Characters/Vests/Vest_PCGen_III/"))
  {
   stockOffset = "0.0212 0.2454 0.1564";
   phoneOffset = "0.0062 0.2994 0.1794";
  }
  else if (slotName == "ChestVelcro" && (prefab.Contains("/Vest_AA_A18/") || prefab.Contains("/Vest_Ratnik_6B46/")))
  {
   stockOffset = "0 0.2101 0.1643";
   phoneOffset = "0.004 0.237 0.159";
  }
  else if (slotName == "ChestVelcro" && prefab.Contains("/Vest_AACPC/"))
  {
   stockOffset = "0.0069 0.204 0.1701";
   phoneOffset = "0.004 0.237 0.167";
  }
  else if (slotName == "ChestVelcro" && prefab.Contains("/Vest_AVS/"))
  {
   stockOffset = "0.0054 0.1832 0.1684";
   phoneOffset = "0.004 0.237 0.162";
  }
  else if (slotName == "ChestVelcro" && prefab.Contains("/Vest_CPC_NCPC/"))
  {
   stockOffset = "0.0054 0.1945 0.1732";
   phoneOffset = "0.004 0.237 0.169";
  }
  else if (slotName == "ChestVelcro" && (prefab.Contains("/Vest_TV102/") || prefab.Contains("/Vest_TV110/")))
  {
   stockOffset = "0 0.1975 0.171";
   phoneOffset = "0.004 0.237 0.159";
   if (prefab.Contains("/Vest_TV102_Neck_"))
    phoneOffset = "0.004 0.213 0.177";
  }
  else if (slotName == "ChestVelcro" && (prefab.Contains("/Vest_TV115/") || prefab.Contains("/Vest_TV119/")))
  {
   stockOffset = "0 0.1781 0.156";
   phoneOffset = "0.004 0.237 0.165";
  }
  else if (slotName == "ChestVelcro" && prefab.Contains("/Vest_TV150/"))
  {
   stockOffset = "0 0.213 0.1757";
   phoneOffset = "0.004 0.237 0.172";
  }
  else if (slotName == "ChestVelcro" && (prefab.Contains("/Vest_KBS_Strelok/") || prefab.Contains("/Vest_Taktika/")))
  {
   stockOffset = "0 0.1965 0.1552";
   phoneOffset = "0.004 0.237 0.147";
  }
  else
  {
   // Preserve the carrier's own patch depth and orientation. Only lift low
   // mounts within the known chest range. Reapplying this is idempotent.
   vector local[4];
   item.GetLocalTransform(local);
   if (local[1][1] > 0.85 && local[3][1] >= 0.19 && local[3][1] < 0.265 && local[3][2] > 0.08 && local[3][2] < 0.22)
   {
    local[3] = Vector(local[3][0], 0.265, local[3][2]);
    item.SetLocalTransform(local);
   }
   return;
  }

  // Change the phone's own transform only. The next patch uses the original slot.
  vector transform[4];
  item.GetLocalTransform(transform);
  if (vector.DistanceSq(transform[3], stockOffset) < 0.000001)
  {
   // Leave side clearance while turning. Scale the mount and hinged panel together.
   if (slotName == "ChestVelcro")
   {
    // Keep the original rearward tilt but remove the patch roll.
    vector up = Vector(0, transform[1][1], transform[1][2]);
    if (up.LengthSq() < 0.5)
     return;
    up.Normalize();
    transform[0] = "0.90 0 0";
    transform[1] = up * 0.90;
    transform[2] = Vector(0, -up[2], up[1]) * 0.90;
   }
   transform[3] = phoneOffset;
   item.SetLocalTransform(transform);
  }
 }

 override void EOnFrame(IEntity owner, float timeSlice)
 {
  // Idle and remote accessories never register local input. Throttle slot
  // checks, but react immediately when a worn phone is lost or transferred.
  if (s_LocalPhone != this && !m_Listening && !m_FallbackVisual)
  {
   m_IdleCheck -= timeSlice;
   if (m_IdleCheck > 0)
    return;
   m_IdleCheck = 0.2;
  }
  InventoryStorageSlot slot;
  if (m_Item)
  {
   slot = m_Item.GetParentSlot();
   FitPatchMount(owner, slot);
  }

  bool worn = IsWornByLocalPlayer();
  if (m_FallbackVisual && (!worn || IsFrontPatchSlot(slot)))
   UnmountWithoutPatch();

  if (s_LocalPhone == this && !worn)
   s_LocalPhone = null;
  if (worn && !s_LocalPhone)
   s_LocalPhone = this;
  if (!worn && !m_Listening && !m_Display)
   return;

  IEntity source = owner;
  if (m_FallbackVisual)
   source = m_FallbackVisual;
  ATK_PhoneDisplayComponent display = ATK_PhoneDisplayComponent.Cast(source.FindComponent(ATK_PhoneDisplayComponent));
  if (m_Display && m_Display != display)
   m_Display.SetActive(false);
  m_Display = display;

  bool active = worn && s_LocalPhone == this && !ATK_PhoneGadgetComponent.IsLocalHandheldActive();
  if (m_Display)
   m_Display.SetActive(active);
  if (!worn)
   m_Display = null;

  InputManager input = GetGame().GetInputManager();
  if (!input)
   return;
  if (active && !m_Listening)
  {
   input.AddActionListener("ATK_OpenMountedPhone", EActionTrigger.DOWN, OnInspectPhone);
   m_Listening = true;
  }
  else if (!active && m_Listening)
  {
   input.RemoveActionListener("ATK_OpenMountedPhone", EActionTrigger.DOWN, OnInspectPhone);
   m_Listening = false;
  }
  if (active && !GetGame().GetMenuManager().IsAnyMenuOpen())
   input.ActivateContext("ATK_PhoneContext");
 }

 ATK_PhoneDisplayComponent GetMountedDisplay()
 {
  if (s_LocalPhone == this && IsWornByLocalPlayer() && !ATK_PhoneGadgetComponent.IsLocalHandheldActive())
   return m_Display;
  return null;
 }

 static ATK_PhoneDisplayComponent GetLocalMountedDisplay()
 {
  if (s_LocalPhone)
   return s_LocalPhone.GetMountedDisplay();
  return null;
 }

 protected void OnInspectPhone()
 {
  ATK_PhoneDisplayComponent display = GetMountedDisplay();
  if (display)
  {
   display.SetInspect(!display.IsInspecting());
  }
 }

 override void OnDelete(IEntity owner)
 {
  if (System.IsConsoleApp())
   return;
  if (s_LocalPhone == this)
   s_LocalPhone = null;
  if (m_Listening && GetGame() && GetGame().GetInputManager())
   GetGame().GetInputManager().RemoveActionListener("ATK_OpenMountedPhone", EActionTrigger.DOWN, OnInspectPhone);
  UnmountWithoutPatch();
 }
}

class ATK_MountedPhoneAccess
{
 static ATK_PhoneDisplayComponent FindDisplay(IEntity owner, int depth = 0)
 {
  if (!owner || depth > 12)
   return null;
  if (owner == SCR_PlayerController.GetLocalControlledEntity())
   return ATK_MountedPhoneComponent.GetLocalMountedDisplay();
  ATK_MountedPhoneComponent phone = ATK_MountedPhoneComponent.Cast(owner.FindComponent(ATK_MountedPhoneComponent));
  if (phone)
   return phone.GetMountedDisplay();

  IEntity child = owner.GetChildren();
  while (child)
  {
   ATK_PhoneDisplayComponent display = FindDisplay(child, depth + 1);
   if (display)
    return display;
   child = child.GetSibling();
  }
  return null;
 }
}

class ATK_OpenMountedPhoneAction : ScriptedUserAction
{
 override bool HasLocalEffectOnlyScript() { return true; }
 override bool CanBeShownScript(IEntity user)
 {
  return !System.IsConsoleApp() && user && user == SCR_PlayerController.GetLocalControlledEntity() && ATK_MountedPhoneAccess.FindDisplay(GetOwner());
 }
 override bool CanBePerformedScript(IEntity user) { return CanBeShownScript(user); }

 override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
 {
  if (System.IsConsoleApp() || !pUserEntity || pUserEntity != SCR_PlayerController.GetLocalControlledEntity())
   return;
  ATK_PhoneDisplayComponent display = ATK_MountedPhoneAccess.FindDisplay(pOwnerEntity);
  if (display)
  {
   GetGame().GetMenuManager().CloseMenuByPreset(ChimeraMenuPreset.Inventory20Menu);
   GetGame().GetCallqueue().CallLater(display.SetInspect, 50, false, true, true);
  }
 }
}

class ATK_AssignCarrierAction : ScriptedUserAction
{
 override bool HasLocalEffectOnlyScript() { return true; }

 protected ATK_MountedPhoneComponent GetPhone()
 {
  return ATK_MountedPhoneComponent.Cast(GetOwner().FindComponent(ATK_MountedPhoneComponent));
 }

 override bool GetActionNameScript(out string outName)
 {
  ATK_MountedPhoneComponent phone = GetPhone();
  if (!phone)
   return false;
  outName = "Aggancia ATAK al giubbotto";
  if (phone.CanUnmountWithoutPatch(SCR_PlayerController.GetLocalControlledEntity()))
   outName = "Sgancia ATAK dal giubbotto";
  return true;
 }

 override bool CanBeShownScript(IEntity user)
 {
  ATK_MountedPhoneComponent phone = GetPhone();
  return !System.IsConsoleApp() && phone && user && user == SCR_PlayerController.GetLocalControlledEntity()
   && (phone.CanMountWithoutPatch(user) || phone.CanUnmountWithoutPatch(user));
 }

 override bool CanBePerformedScript(IEntity user) { return CanBeShownScript(user); }

 override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
 {
  if (System.IsConsoleApp() || !pUserEntity || pUserEntity != SCR_PlayerController.GetLocalControlledEntity())
   return;
  ATK_MountedPhoneComponent phone = GetPhone();
  if (!phone)
   return;
  if (phone.CanUnmountWithoutPatch(pUserEntity))
   phone.UnmountWithoutPatch();
  else
   phone.MountWithoutPatch(pUserEntity);
 }
}

// RHS normally treats any item inside a worn backpack as already attached.
class ATK_AttachPatchAction : RHS_AttachToClothAction
{
 override bool IsClothEntityCompatible(IEntity clothEntity, out LoadoutSlotInfo compatibleSlot, out int slotID, IEntity user, bool searchForEmpty = true)
 {
  if (searchForEmpty && m_sTargetSlotName.IsEmpty())
  {
   m_sTargetSlotName = "TopChestVelctro";
   bool foundUpper = super.IsClothEntityCompatible(clothEntity, compatibleSlot, slotID, user, searchForEmpty);
   m_sTargetSlotName = string.Empty;
   if (foundUpper)
    return true;
  }
  return super.IsClothEntityCompatible(clothEntity, compatibleSlot, slotID, user, searchForEmpty);
 }

 override bool IsAttachedToWornClothEntity(IEntity object)
 {
  InventoryItemComponent item = InventoryItemComponent.Cast(object.FindComponent(InventoryItemComponent));
  return item && ATK_MountedPhoneComponent.IsFrontPatchSlot(item.GetParentSlot());
 }
}

