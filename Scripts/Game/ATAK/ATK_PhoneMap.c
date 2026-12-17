// All phone content is rendered on the device mesh, without a menu.
modded enum EMapEntityMode
{
 ATK_PHONE
}

class ATK_PhoneState
{
 static ref array<vector> Points = {};
}

modded class SCR_MapEntity
{
 override void OpenMap(MapConfiguration config)
 {
  super.OpenMap(config);
  // Vanilla OpenMap disables the character camera for every map mode.
  if (!System.IsConsoleApp() && config && config.MapEntityMode == EMapEntityMode.ATK_PHONE)
  {
   PlayerController controller = GetGame().GetPlayerController();
   if (controller && GetGame().GetCameraManager().CurrentCamera() == controller.GetPlayerCamera())
    controller.SetCharacterCameraRenderActive(true);
  }
 }
}

