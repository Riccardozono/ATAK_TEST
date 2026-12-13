[EntityEditorProps(category: "GameScripted/ATAK", description: "ATAK phone with physical display")]
class ATK_PhoneGadgetComponentClass : SCR_GadgetComponentClass { }
class ATK_PhoneGadgetComponent : SCR_GadgetComponent
{
 protected static ATK_PhoneGadgetComponent s_LocalHandheld;
 static bool IsLocalHandheldActive() { return s_LocalHandheld != null; }
 protected ATK_PhoneDisplayComponent GetDisplay()
 {
  return ATK_PhoneDisplayComponent.Cast(GetOwner().FindComponent(ATK_PhoneDisplayComponent));
 }
 override EGadgetType GetType() { return EGadgetType.SPECIALIST_ITEM; }

 override void ToggleFocused(bool enable)
 {
  super.ToggleFocused(enable);
  if (System.IsConsoleApp() || !m_CharacterOwner || m_CharacterOwner != SCR_PlayerController.GetLocalControlledEntity())
   return;
  ATK_PhoneDisplayComponent display = GetDisplay();
  if (display)
   display.SetInspect(enable, false);
 }
 override protected void ModeSwitch(EGadgetMode mode, IEntity charOwner)
 {
  super.ModeSwitch(mode, charOwner);
  if (System.IsConsoleApp())
   return;
  bool localHand = charOwner && mode == EGadgetMode.IN_HAND && charOwner == SCR_PlayerController.GetLocalControlledEntity();
  if (localHand)
   s_LocalHandheld = this;
  else if (s_LocalHandheld == this)
   s_LocalHandheld = null;
  ATK_PhoneDisplayComponent display = GetDisplay();
  if (display)
   display.SetActive(localHand);
 }
 override protected void ModeClear(EGadgetMode mode)
 {
  if (s_LocalHandheld == this)
   s_LocalHandheld = null;
  ATK_PhoneDisplayComponent display = GetDisplay();
  if (display)
   display.SetActive(false);
  super.ModeClear(mode);
 }
}
class ATK_OpenPhoneAction : ScriptedUserAction
{
 override bool HasLocalEffectOnlyScript() { return true; }
 override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
 {
  if (System.IsConsoleApp() || !pOwnerEntity || !pUserEntity || pUserEntity != SCR_PlayerController.GetLocalControlledEntity())
   return;
  ATK_PhoneGadgetComponent gadget = ATK_PhoneGadgetComponent.Cast(pOwnerEntity.FindComponent(ATK_PhoneGadgetComponent));
  if (gadget)
   gadget.ToggleFocused(true);
 }
}

