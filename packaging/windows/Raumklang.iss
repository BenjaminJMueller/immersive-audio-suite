; Windows installer for Raumklang (Inno Setup 6). Built by CI (.github/workflows/ci.yml):
;   iscc /DAppVersion=0.1.N /DSourceDir=<folder with Raumklang.exe and Plugins\> /DIconFile=<icon.ico> /O<out> Raumklang.iss
; Installs the app to "C:\Program Files\Raumklang", the VST3 plugins to
; "C:\Program Files\Common Files\VST3", adds a Start menu entry and an uninstaller.
; The app's updater runs the same setup silently (/SILENT), so an update keeps the folder.

#ifndef AppVersion
  #define AppVersion "0.1.0"
#endif
#ifndef SourceDir
  #define SourceDir "pkg\Raumklang"
#endif

[Setup]
; Never change the AppId: Windows recognises installed versions by it.
AppId={{3ED85D32-33D0-4DA9-A2F7-B7AA5E4DD0C8}
AppName=Raumklang
AppVersion={#AppVersion}
AppVerName=Raumklang {#AppVersion}
AppPublisher=Benjamin Müller
AppPublisherURL=https://github.com/BenjaminJMueller/immersive-audio-suite
AppSupportURL=https://github.com/BenjaminJMueller/immersive-audio-suite/issues
AppUpdatesURL=https://github.com/BenjaminJMueller/immersive-audio-suite/releases/latest
VersionInfoVersion={#AppVersion}
DefaultDirName={autopf}\Raumklang
DefaultGroupName=Raumklang
DisableProgramGroupPage=yes
DisableDirPage=auto
; The VST3 folder under Program Files needs administrator rights.
PrivilegesRequired=admin
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
MinVersion=10.0
WizardStyle=modern
#ifdef IconFile
SetupIconFile={#IconFile}
#endif
UninstallDisplayIcon={app}\Raumklang.exe
UninstallDisplayName=Raumklang
LicenseFile={#SourceDir}\LICENSE.md
OutputBaseFilename=Raumklang-{#AppVersion}-Windows-Setup
Compression=lzma2/max
SolidCompression=yes
; Raumklang quits itself before an update; a running copy is closed and started again.
CloseApplications=yes
RestartApplications=no
ShowLanguageDialog=auto

[Languages]
Name: "de"; MessagesFile: "compiler:Languages\German.isl"
Name: "en"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
de.DesktopIcon=Verknüpfung auf dem Desktop
en.DesktopIcon=Shortcut on the desktop
de.StartApp=Raumklang starten
en.StartApp=Start Raumklang

[Tasks]
Name: "desktopicon"; Description: "{cm:DesktopIcon}"; Flags: unchecked

[InstallDelete]
; Plugins of earlier versions that were renamed or removed.
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Raum.vst3"
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Rückweg.vst3"
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Rueckweg.vst3"
; A plugin bundle is a folder: replace it as a whole, so no file of an older build stays behind.
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Quelle.vst3"
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Return.vst3"

[Files]
Source: "{#SourceDir}\Raumklang.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourceDir}\LICENSE.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourceDir}\THIRD_PARTY_NOTICES.md"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#SourceDir}\Plugins\*"; DestDir: "{commoncf64}\VST3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{autoprograms}\Raumklang"; Filename: "{app}\Raumklang.exe"; Comment: "Raumklang"
Name: "{autodesktop}\Raumklang"; Filename: "{app}\Raumklang.exe"; Tasks: desktopicon

[Run]
; Also after a silent update from within the app: start the new version as the signed-in user.
Filename: "{app}\Raumklang.exe"; Description: "{cm:StartApp}"; Flags: nowait postinstall runasoriginaluser

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Quelle.vst3"
Type: filesandordirs; Name: "{commoncf64}\VST3\Raumklang Return.vst3"
