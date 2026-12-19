modded class SCR_KeybindSetting
{
 override void InsertCategoriesToComboBox()
 {
  if (m_KeybindConfig && m_KeybindConfig.m_KeyBindingCategories)
  {
   bool exists;
   foreach (SCR_KeyBindingCategory existing : m_KeybindConfig.m_KeyBindingCategories)
    if (existing && existing.m_sName == "ATAK")
     exists = true;
   if (!exists)
   {
    SCR_KeyBindingCategory category = new SCR_KeyBindingCategory();
    category.m_sName = "ATAK";
    category.m_sDisplayName = "ATAK";
    category.m_KeyBindingEntries = {};
    AddPhoneBinding(category, "ATK_OpenMountedPhone", "Apri / chiudi il telefono sul petto");
    AddPhoneBinding(category, "ATK_ZoomIn", "Telefono: aumenta zoom");
    AddPhoneBinding(category, "ATK_ZoomOut", "Telefono: riduci zoom");
    AddPhoneBinding(category, "ATK_GPS", "Telefono: segui GPS");
    AddPhoneBinding(category, "ATK_AddPoint", "Telefono: aggiungi punto");
    AddPhoneBinding(category, "ATK_UndoPoint", "Telefono: annulla punto");
    AddPhoneBinding(category, "ATK_North", "Telefono: scorri a nord");
    AddPhoneBinding(category, "ATK_South", "Telefono: scorri a sud");
    AddPhoneBinding(category, "ATK_West", "Telefono: scorri a ovest");
    AddPhoneBinding(category, "ATK_East", "Telefono: scorri a est");
    AddPhoneBinding(category, "ATK_TiltMore", "Telefono: aumenta l'inclinazione");
    AddPhoneBinding(category, "ATK_Light", "Telefono: Luminosita display");
    AddPhoneBinding(category, "ATK_Read", "Telefono: Posizione di lettura");
    AddPhoneBinding(category, "ATK_TiltLess", "Telefono: riduci l'inclinazione");
    m_KeybindConfig.m_KeyBindingCategories.Insert(category);
   }
  }
  super.InsertCategoriesToComboBox();
 }

 protected void AddPhoneBinding(SCR_KeyBindingCategory category, string action, string label)
 {
  SCR_KeyBindingEntry entry = new SCR_KeyBindingEntry();
  entry.m_sActionName = action;
  entry.m_sDisplayName = label;
  entry.m_sPreset = "click";
  entry.m_aPlatforms = {};
  category.m_KeyBindingEntries.Insert(entry);
 }
}
