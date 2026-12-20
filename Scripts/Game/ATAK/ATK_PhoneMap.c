// All phone content is rendered on the device mesh, without a menu.
modded enum EMapEntityMode
{
 ATK_PHONE
}

class ATK_PhoneState
{
 static ref array<vector> Points = {};
 static float Tilt = 90;
 static int Light;
 protected static bool s_Loaded;
 protected static bool s_Dirty;
 protected static const string PREFS = "$profile:ATAK_TEST_display_v1.txt";

 static void LoadDisplay()
 {
  if (s_Loaded)
   return;
  s_Loaded = true;
  if (!FileIO.FileExists(PREFS))
   return;
  FileHandle file = FileIO.OpenFile(PREFS, FileMode.READ);
  if (!file)
   return;
  string angle, level;
  file.ReadLine(angle);
  file.ReadLine(level);
  file.Close();
  int tilt = angle.ToInt();
  if (tilt >= 65 && tilt <= 105 && tilt % 5 == 0)
   Tilt = tilt;
  Light = Math.ClampInt(level.ToInt(), 0, 2);
 }

 static void SetDisplay(float angle, int level)
 {
  if (Tilt == angle && Light == level)
   return;
  Tilt = angle;
  Light = level;
  s_Dirty = true;
 }

 static void SaveDisplay()
 {
  if (!s_Dirty)
   return;
  FileHandle file = FileIO.OpenFile(PREFS, FileMode.WRITE);
  if (!file)
   return;
  file.WriteLine(Tilt.ToString());
  file.WriteLine(Light.ToString());
  file.Close();
  s_Dirty = false;
 }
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

// The phone already shows coordinates on its own screen.
modded class SCR_MapLocator
{
 override protected void ShowMapHint(MapConfiguration config)
 {
  if (config && config.MapEntityMode == EMapEntityMode.ATK_PHONE)
   return;

  super.ShowMapHint(config);
 }
}
