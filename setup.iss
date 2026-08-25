; =====================================================================
;  XeonCalc Professional Installer Script (Inno Setup 7)
;  High-Performance Multi-Disciplinary Desktop Scientific Calculator
; =====================================================================

#define MyAppName "XeonCalc"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Xeon Software Studio"
#define MyAppURL "https://github.com/xeonsoftware/xeoncalc"
#define MyAppExeName "XeonCalc.exe"
#define MyAppIcon "images\logo.ico"

[Setup]
; App Metadata
AppId={{E8F9B731-C64A-4D78-9B21-0A5C8E19284F}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppVerName={#MyAppName} v{#MyAppVersion} Pro
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}

; Destination Directories
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
DisableProgramGroupPage=no

; Output Configuration
OutputDir=installer
OutputBaseFilename=XeonCalc_v{#MyAppVersion}_Setup
SetupIconFile={#MyAppIcon}
UninstallDisplayIcon={app}\{#MyAppExeName}

; Compression and Optimization
Compression=lzma2/ultra64
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible

; UI Styling & Modern Wizard
WizardStyle=modern
WizardSizePercent=110
DisableWelcomePage=no

; Privileges and System Integration
PrivilegesRequired=lowest
PrivilegesRequiredOverridesAllowed=dialog
ChangesAssociations=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[CustomMessages]
english.CreateDesktopIcon=Buat ikon pintasan di Desktop (Create Desktop Shortcut)
english.LaunchProgram=Jalankan XeonCalc sekarang (Launch XeonCalc)

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "Pintasan (Shortcuts):"; Flags: unchecked

[Files]
; Main Executable and Assets
Source: "bin\{#MyAppExeName}"; DestDir: "{app}"; Flags: ignoreversion
Source: "images\logo.ico"; DestDir: "{app}\images"; Flags: ignoreversion
Source: "images\logo.png"; DestDir: "{app}\images"; Flags: ignoreversion

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\images\logo.ico"
Name: "{group}\{cm:UninstallProgram,{#MyAppName}}"; Filename: "{uninstallexe}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; IconFilename: "{app}\images\logo.ico"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram}"; Flags: nowait postinstall skipifsilent

[Registry]
Root: HKA; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}"; Flags: uninsdeletekeyifempty
Root: HKA; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}"; ValueType: string; ValueName: "InstallPath"; ValueData: "{app}"; Flags: uninsdeletevalue
Root: HKA; Subkey: "Software\{#MyAppPublisher}\{#MyAppName}"; ValueType: string; ValueName: "Version"; ValueData: "{#MyAppVersion}"; Flags: uninsdeletevalue

[Code]
function InitializeSetup(): Boolean;
begin
  Result := True;
end;
