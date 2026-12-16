#define MyAppName "Blood & Iron"
#define MyAppVersion "0.1.0"
[Setup]
AppId={{B0A1D1F0-1A57-4E61-881D-BA0012026001}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
DefaultDirName={autopf}\Blood and Iron
DefaultGroupName=Blood & Iron
OutputDir=..\dist
OutputBaseFilename=BloodAndIron_Setup
ArchitecturesInstallIn64BitMode=x64
Compression=lzma2
SolidCompression=yes
[Files]
Source: "..\release\*"; DestDir: "{app}"; Flags: recursesubdirs ignoreversion
[Icons]
Name: "{autoprograms}\Blood & Iron"; Filename: "{app}\BloodAndIron.exe"
Name: "{autdesktop}\Blood & Iron"; Filename: "{app}\BloodAndIron.exe"
