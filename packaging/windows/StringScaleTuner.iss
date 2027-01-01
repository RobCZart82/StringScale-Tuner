; Build only after package_preview.py and verify_preview.py have succeeded.
#ifndef StageDir
  #error StageDir is required
#endif
#ifndef OutputDir
  #error OutputDir is required
#endif
#ifndef AppVersion
  #error AppVersion is required
#endif
#ifndef NumericVersion
  #error NumericVersion is required
#endif
#ifndef SetupName
  #error SetupName is required
#endif

[Setup]
AppId=org.robczart.stringscaletuner
AppName=StringScale Tuner
AppVersion={#AppVersion}
AppPublisher=RobCZart82
AppPublisherURL=https://github.com/RobCZart82/StringScale-Tuner
AppSupportURL=https://github.com/RobCZart82/StringScale-Tuner/issues
DefaultDirName={localappdata}\Programs\StringScaleTuner
DefaultGroupName=StringScale Tuner
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0.17763
OutputDir={#OutputDir}
OutputBaseFilename={#SetupName}
VersionInfoVersion={#NumericVersion}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
SetupIconFile=..\..\resources\icons\StringScaleTuner.ico
UninstallDisplayIcon={app}\bin\StringScaleTuner.exe
CloseApplications=yes
RestartApplications=no
LicenseFile={#StageDir}\LICENSE

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"
Name: "hungarian"; MessagesFile: "compiler:Languages\Hungarian.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked

[InstallDelete]
; Only obsolete app-local files from earlier releases.
Type: files; Name: "{app}\bin\avcodec-61.dll"
Type: files; Name: "{app}\bin\avformat-61.dll"
Type: files; Name: "{app}\bin\avutil-59.dll"
Type: files; Name: "{app}\bin\swresample-5.dll"
Type: files; Name: "{app}\bin\swscale-8.dll"
Type: files; Name: "{app}\bin\concrt140.dll"
Type: files; Name: "{app}\bin\msvcp140.dll"
Type: files; Name: "{app}\bin\msvcp140_1.dll"
Type: files; Name: "{app}\bin\msvcp140_2.dll"
Type: files; Name: "{app}\bin\msvcp140_atomic_wait.dll"
Type: files; Name: "{app}\bin\msvcp140_codecvt_ids.dll"
Type: files; Name: "{app}\bin\vcruntime140.dll"
Type: files; Name: "{app}\bin\vcruntime140_1.dll"
Type: files; Name: "{app}\plugins\multimedia\ffmpegmediaplugin.dll"
Type: files; Name: "{app}\licenses\FFmpeg-LICENSE.md"
Type: files; Name: "{app}\licenses\LGPL-2.1-FFmpeg.txt"

[Files]
Source: "{#StageDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\StringScale Tuner"; Filename: "{app}\bin\StringScaleTuner.exe"; WorkingDir: "{app}\bin"
Name: "{group}\User manual (English)"; Filename: "{app}\manuals\StringScale-Tuner-User-Manual-EN.pdf"
Name: "{group}\Felhasznaloi kezikonyv (Magyar)"; Filename: "{app}\manuals\StringScale-Tuner-User-Manual-HU.pdf"
Name: "{autodesktop}\StringScale Tuner"; Filename: "{app}\bin\StringScaleTuner.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\bin\StringScaleTuner.exe"; Description: "{cm:LaunchProgram,StringScale Tuner}"; Flags: nowait postinstall skipifsilent

[CustomMessages]
english.VCRequired=Install or update Microsoft Visual C++ v14 Redistributable (x64) first. Then run this installer again.%n%nOpen the official Microsoft download?%nhttps://aka.ms/vc14/vc_redist.x64.exe
hungarian.VCRequired=Először telepítsd vagy frissítsd a Microsoft Visual C++ v14 Redistributable (x64) csomagot, majd indítsd újra ezt a telepítőt.%n%nMegnyitod a Microsoft hivatalos letöltését?%nhttps://aka.ms/vc14/vc_redist.x64.exe

[Code]
function CompatibleRuntime(Name: String): Boolean;
var
  MS, LS: Cardinal;
begin
  Result := GetVersionNumbers(ExpandConstant('{sys}\') + Name, MS, LS) and
            (MS >= ((14 shl 16) + {#VCMinor}));
end;

function InitializeSetup(): Boolean;
var
  ErrorCode: Integer;
begin
  Result := CompatibleRuntime('msvcp140.dll') and CompatibleRuntime('vcruntime140.dll')
            and CompatibleRuntime('vcruntime140_1.dll');
  if not Result then
  begin
    Log('Microsoft Visual C++ v14 x64 runtime missing or outdated');
    if SuppressibleMsgBox(CustomMessage('VCRequired'), mbConfirmation, MB_YESNO, IDNO) = IDYES then
      ShellExec('open', 'https://aka.ms/vc14/vc_redist.x64.exe', '', '', SW_SHOWNORMAL, ewNoWait, ErrorCode);
  end;
end;
