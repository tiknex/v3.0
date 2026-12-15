; Inno Setup diegimo scenarijus programai "Studentai" (v3.0)
; Kompiliavimas: atidaryti si faila Inno Setup programoje ir spausti Build -> Compile
; Rezultatas: Output\setup.exe

#define VardasPavarde "Vakaris-Truska"

#define Programa "Studentai"
#define Versija "3.0"
#define ExeFailas "studentai.exe"

[Setup]
AppId={{5B2E6CDE-9F75-48DE-A5FD-EAA420C9405F}
AppName={#Programa}
AppVersion={#Versija}
AppPublisher=VU {#VardasPavarde}
; Diegimo aplankas: C:\Program Files\VU\Vardenis-Pavardenis
DefaultDirName={autopf}\VU\{#VardasPavarde}
; Start meniu aplankas: VU -> Vardenis-Pavardenis
DefaultGroupName=VU\{#VardasPavarde}
DisableProgramGroupPage=yes
; Diegimui i Program Files reikia administratoriaus teisiu
PrivilegesRequired=admin
; 64 bitu programa -> diegiama i "C:\Program Files", o ne "Program Files (x86)"
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir=Output
OutputBaseFilename=setup
Compression=lzma2
SolidCompression=yes
UninstallDisplayIcon={app}\{#ExeFailas}

[Files]
; Programa ir musu biblioteka (DLL)
Source: "dist\studentai.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "dist\studentai.dll"; DestDir: "{app}"; Flags: ignoreversion
; C++ bibliotekos, reikalingos programai veikti
Source: "dist\libstdc++-6.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "dist\libgcc_s_seh-1.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "dist\libwinpthread-1.dll"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist
; Naudojimosi instrukcija
Source: "instrukcija.txt"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
; Start meniu: VU -> Vardenis-Pavardenis
Name: "{group}\{#Programa}"; Filename: "{app}\{#ExeFailas}"; WorkingDir: "{app}"
Name: "{group}\Naudojimosi instrukcija"; Filename: "{app}\instrukcija.txt"
Name: "{group}\Pasalinti {#Programa}"; Filename: "{uninstallexe}"
; Nuoroda darbalaukyje
Name: "{autodesktop}\{#Programa}"; Filename: "{app}\{#ExeFailas}"; WorkingDir: "{app}"

[Registry]
; Programa visada paleidziama su administratoriaus teisemis
; (tas pats, kas Properties -> Compatibility -> "Run this program as an administrator").
; Reikia, nes programa raso failus i savo aplanka C:\Program Files\...
Root: HKLM; Subkey: "Software\Microsoft\Windows NT\CurrentVersion\AppCompatFlags\Layers"; ValueType: string; ValueName: "{app}\{#ExeFailas}"; ValueData: "~ RUNASADMIN"; Flags: uninsdeletevalue

[Run]
Filename: "{app}\{#ExeFailas}"; Description: "Paleisti programa"; WorkingDir: "{app}"; Flags: postinstall nowait skipifsilent shellexec

[UninstallDelete]
; Pasalinant istrinami ir programos sugeneruoti failai
Type: files; Name: "{app}\*.txt"
