# wslpm — WSL Partition Manager (C++ Native)

> Originally conceived to solve a specific problem: mounting encrypted Linux partitions (LUKS, LVM) directly in Windows via WSL2 — without dual-booting or running a full VM.

A native Win32 utility for mounting Linux volumes (LVM, LUKS, ext4, xfs, btrfs, NTFS, VFAT) via WSL2 on Windows 11.

<p align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/main-dark.png">
    <img src="docs/main-light.png" alt="The list of disks with their volumes: an encrypted partition is connected, the others have a Connect button" width="846">
  </picture>
</p>

## Features

- **One window, one list** — every disk with its volumes underneath, each with its own Connect / Open / Disconnect button
- **Connection wizard** — three questions with a ready answer to each, for those who do not want to know what a partition is
- **Nothing to configure** — the volume type, the device inside WSL and the mount point are worked out automatically; "More options" is there for when you want to choose yourself
- **Volume types** — LUKS, LVM, ext4, xfs, btrfs, NTFS (`ntfs3`), exFAT, VFAT, and LUKS and LVM nested in each other
- **Read only by default** — and really read only: the disk is attached bare, `wsl.exe` never mounts it read-write behind your back, and the journal of ext4, xfs and btrfs is not replayed
- **LUKS encryption** — password or key file, asked for only when the volume turns out to be encrypted, with another try after a typo
- **No sudo password** — commands run as root through `wsl -u root`
- **Missing tools** — offers to install `cryptsetup` or `lvm2` when a volume needs them
- **Honest disconnect** — unmounts, closes LVM and LUKS and gives the disk back to Windows; a volume in use stays connected and says so
- **Eject** — disconnects everything on a USB disk and ejects it the way Windows does
- **Volume labels** — the name given to an ext4, xfs, btrfs or LUKS2 volume is shown in the list
- **Asks before it matters** — a disk with drive letters leaves Windows only after a confirmation, a folder with files in it is not mounted over, and Windows waits with a shutdown while a volume is connected for writing
- **Live list** — disks appear and disappear as they are plugged in; volumes left connected by an earlier run show up under their disk as connected, with Open and Disconnect
- **WSL image compaction** — gives unused space in a distribution's image, Docker's data image included, back to Windows, with a progress bar
- **Auto-UAC** — requests administrator privileges on launch via embedded manifest
- **Native C++ Win32** — no runtime dependencies
- **Settings window** — Language and Theme pickers, applied at once and remembered between runs
- **Themes** — System / Light / Dark in Windows 11 style: dark title bar, dark scrollbars, dark drop-downs and dialogs; System follows the OS light/dark setting live
- **20 languages** — English, Bahasa Indonesia, Čeština, Deutsch, Español, Français, Italiano, Nederlands, Polski, Português, Svenska, Tiếng Việt, Türkçe, Русский, Українська, العربية, हिन्दी, 中文, 日本語, 한국어, plus Auto (follows the Windows UI language); with Arabic every window, dialog and message is laid out from right to left
- **Log** — every WSL/PowerShell command and its output, with a Copy button

## Build

The program asks for administrator rights and handles disk passwords, so you may prefer to build it yourself. Download the source code, extract it and run:

```cmd
build.bat
```

It checks that the source code is complete and that the C++ compiler and the Windows SDK are there. If something is missing, it says what and offers to install it: Visual Studio Build Tools through `winget`, or the missing part through the installer of the Visual Studio you have. Nothing is downloaded without your yes, and nothing but Microsoft's tools is needed: the program has no third-party dependencies.

By hand: **Visual Studio 2019 or newer** (or its Build Tools) with the **"Desktop development with C++"** workload. CMake works too:

```cmd
cmake -B build && cmake --build build
```

Output: `build\wslpm.exe` (`build\Debug\wslpm.exe` or `build\Release\wslpm.exe` with CMake)

CMake also builds the tests, which need neither WSL nor a disk: `ctest --test-dir build -C Debug`.

## How to Use

1. **Start the app** and allow the elevation: attaching a physical disk to WSL2 needs administrator rights.

2. **Plug in the disk.** It shows up in the list with its volumes. The system disk is hidden, and service partitions are folded behind a line you can click.

3. **Press Connect** next to the volume. If it is encrypted, enter the password (**Show password** makes it readable) or pick a key file. If Windows uses the disk too, the app names the drive letters that will be gone until you disconnect, and asks first: a disk goes to WSL as a whole. The volume is mounted at `/mnt/disk<N>p<P>` and opens in Explorer.

4. **Press Disconnect** when done, or **Eject** next to a USB disk to disconnect everything on it and unplug it safely.

**Read only** is on by default; clear it before connecting if you need to write. A disk that was not unmounted cleanly may lack its latest changes when read this way, because they are still in the journal; connecting it for writing brings them in. **Open in Explorer** is remembered between runs.

**More options** lets you force the volume type, choose another mount point (an absolute path without spaces or quotes, to a new or empty folder; both apply to the next volume only) and pick the distribution (remembered).

**Keyboard:** arrows move through the list, Enter presses the main button of a row, Delete disconnects or ejects, F5 refreshes, Tab moves between the controls.

**Compact WSL image** lists the images of all distributions and of Docker. Compaction shuts down WSL entirely, so disconnect your volumes first. An image that WSL keeps sparse gives space back by itself and cannot be compacted. If Docker Desktop is running, the app warns that every container will stop.

**Settings** has two pickers, Language and Theme. Both apply the moment they are picked and are remembered. The **!** button next to it shows the version, the author and a link to this repository.

### Connection wizard

The blue **Connection wizard** button does the same in three steps: which disk, which partition, and whether the files are only to be viewed or also changed. The largest Linux partition and "View and copy" are selected already, so pressing Next is usually enough. A disk plugged in meanwhile appears in the list by itself, and the password is asked for if the partition is encrypted.

The last page opens the files and, when you are done, ejects the disk (or disconnects the partition, if the disk is not a USB one). The wizard can be closed at any time: whatever is connected stays connected and is shown in the main window.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/wizard1-dark.png">
  <img src="docs/wizard1-light.png" alt="Step 1 of 3: which disk do you want to open" width="49%" align="top">
</picture>
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/wizard2-dark.png">
  <img src="docs/wizard2-light.png" alt="Step 2 of 3: which partition has your files" width="49%" align="top">
</picture>
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/wizard3-dark.png">
  <img src="docs/wizard3-light.png" alt="Step 3 of 3: view and copy, or also change the files" width="49%" align="top">
</picture>
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/wizard4-dark.png">
  <img src="docs/wizard4-light.png" alt="Done: buttons to open the files and to eject the disk" width="49%" align="top">
</picture>

### Password and settings

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/password-dark.png">
  <img src="docs/password-light.png" alt="The LUKS password dialog with Show password and Key file" width="46%" align="top">
</picture>
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/settings-dark.png">
  <img src="docs/settings-light.png" alt="The settings window: language and theme" width="50%" align="top">
</picture>

## How It Works (Internals)

The app runs in one copy: starting it again brings the open window to the front.

### Architecture

```
main.cpp          — WinMain entry point, Common Controls init
app.cpp / app.h   — The window: the list, the options, dialogs, background scans and operations
wsl_bridge.cpp/h  — Process spawning (CreateProcess + pipes), WSL/PowerShell communication
operations.cpp/h  — Disk discovery, connect / disconnect / eject, compaction
theme.cpp / .h    — Light/dark palettes, dark mode for controls and title bar, layout constants
i18n.cpp / .h     — Ids of the user visible strings, list of languages, language selection
lang/*.h          — The strings, one file per language
prefs.h           — The stored choices in HKCU\Software\wslpm: language, theme, distribution, Open in Explorer
resource.h        — Control IDs and custom window messages
tests/            — Self-checks, run by ctest and on GitHub; opstest works against a pretend WSL
```

### Disk Discovery

`Operations::getPhysicalDisks()` runs a PowerShell script via `powershell.exe -EncodedCommand`:

```powershell
Get-Disk | ForEach-Object { ... Get-Partition ... }
```

Output is parsed tab-delimited: number, model, size, bus type, device path, system/boot flags and the partitions with their offsets. The first sectors of every partition are then read directly to tell what is on it, so the type and the label show before anything is connected. If Windows does not answer, the last list stays and the status line says so.

### WSL Communication

`WSLBridge` starts one child process at a time with redirected stdin/stdout/stderr:

- **Shell scripts** — `wsl.exe -d <distro> -u root -- sh`, the script goes through stdin. WSL lets the owner of a distribution in as root without a password. Only POSIX `sh` is assumed, so Alpine works too.
- **`wsl.exe` commands** — output decoded as UTF-16LE
- **PowerShell** — base64-encoded script, output decoded as UTF-8
- **`diskpart`** — output decoded with the console OEM codepage; its percentages drive the progress bar

All system binaries are launched by absolute `System32` path (`SysExe()`) rather than by bare name, to avoid PATH/CWD hijacking under elevation. For the same reason libraries are loaded from `System32` only (`/DEPENDENTLOADFLAG:0x800`), PowerShell gets its own module folder only, and the `diskpart` script is held open and read back before it runs. Paths and device names are single-quoted for the shell; the distribution name is quoted for `wsl.exe`.

Every command runs in a job object with a time limit, so a hung one is ended together with its children. `diskpart` has no limit: a large image may take hours. `WSL_DISABLE_WARNINGS=1` keeps the notices of `wsl.exe` out of the output.

### Connecting

1. **Attach**: `wsl.exe --mount \\.\PHYSICALDRIVE<N> --bare`
2. **Find the device**: the disk in `/sys/block` that was not there before, checked by size. If two disks fit equally well, the app refuses instead of guessing.
3. **Find the partition** by its offset, which is the same for Windows and Linux; the numbering is not.
4. **Detect the type** with `blkid`, and open a container and repeat with what is inside:
   - LUKS: `cryptsetup luksOpen <dev> luks-<uuid>`
   - LVM: `vgchange -ay <VG>`, then every logical volume except swap
5. **Mount** with options that fit the file system:
   - read only: `ro,noload` for ext4, `ro,norecovery` for xfs, `ro,rescue=nologreplay` for btrfs, because a plain `ro` still replays the journal, and that writes to the disk
   - NTFS, exFAT and VFAT: `uid=` of the default user of the distribution, which is who Explorer comes as
6. **Keep alive**: a tiny `sh` loop runs in the distribution until the volume is unmounted, because WSL may stop a distribution nothing runs in.

If any step fails, everything opened so far is closed again and the disk goes back to Windows.

Plain NTFS falls back from the `ntfs3` kernel driver to the legacy read-only `ntfs` driver when the kernel lacks `ntfs3`.

### Disconnecting

`umount`, then `vgchange -an`, `cryptsetup luksClose` and `wsl.exe --unmount`, each only when no other connected volume needs it. A lazy `umount -l` is never used: it reports success while data is still being written. If the volume is busy, Explorer windows showing it are closed and the unmount is tried again; after that the user is told that the volume is still in use. The folder made for the volume under `/mnt` is removed if it is empty. USB disks are ejected with `CM_Request_Device_Eject`.

### Volumes from an earlier run

After every scan `Operations::syncMounts()` reads `/proc/mounts` in the running distributions, except Docker's own, and follows each block device down through `/sys/block/*/slaves`, so LVM and LUKS layers are known and closed properly.

A disk attached to WSL is offline in Windows, so its partitions may not be listed there. For such disks `findAttached()` finds the device inside WSL by its size, only when that size is unique on both sides, and reads the partitions and file systems from there. Until this first look is done the Connect, Disconnect and Eject buttons stay inactive. A volume whose disk cannot be told for sure is listed under "Connected earlier" and can still be disconnected. A disk that was pulled out while connected leaves its volumes there too; the next disk that gets its number is recognized as another one by its device path.

### Compaction

The connected volumes are looked up again first, so that WSL is not shut down under one connected by hand, and a sparse image is refused before anything is stopped.

`fstrim` tells the image which blocks are free, `wsl --shutdown` releases the file, and a `diskpart` script (`attach vdisk readonly` → `compact vdisk` → `detach vdisk`) shrinks it. This works without Hyper-V's `Optimize-VHD`, so it runs on Windows Home. A failed script is followed by another `detach vdisk`, so the image is not left attached to Windows.

### Theming and language

`theme.cpp` holds one `Palette` per mode plus cached brushes. The strings live in `src/lang/`,
one file per language in the order of the `Str` enum; a missing or extra string does not compile.
To add a language, add its file and a line in `kLanguages` (`i18n.cpp`). Both choices live in `HKCU\Software\wslpm`
(`Theme` = `system`/`dark`/`light`, `Language` = `auto` or a code such as `en`, `de`, `ru`) and are
read in `wWinMain` before the first window exists, because the process app mode has to be set while
nothing is created yet.

Dark mode needs three undocumented `uxtheme.dll` entry points, the same ones every dark win32 app
uses: `SetPreferredAppMode` (ordinal 135) for the process, `FlushMenuThemes` (136), and
`AllowDarkModeForWindow` (133) per window — without the last one the `DarkMode_Explorer`
and `DarkMode_CFD` subclasses are ignored. On top of that the title bar gets
`DWMWA_USE_IMMERSIVE_DARK_MODE` and the corners `DWMWA_WINDOW_CORNER_PREFERENCE`. All of it
degrades to plain light on builds older than Windows 10 1809.

Picking a language or a theme in the settings window saves the choice and posts
`WM_APP_PREFS_CHANGED` to the main window, which destroys its children and builds them again:
a new language needs a new layout (labels are measured with `Theme::textWidth`, so translations
cannot clip) and a new theme needs the controls created under the new app mode. Mount state,
typed values, list contents and the log survive the rebuild. `WM_SETTINGCHANGE` with
`ImmersiveColorSet` triggers the same rebuild while the theme is `system`.

Whether a language is written from right to left is asked from Windows by its code. The main window
and every dialog are then mirrored (`WS_EX_LAYOUTRTL`) and message boxes get `MB_RTLREADING`. Names,
sizes and paths inside a sentence are wrapped by `ltr()`, or a slash would jump to the other end;
the mount point, the password and the log always read from left to right.

The command log stays English on purpose: it contains the commands themselves.

### Threads

Scans and operations run on detached `std::thread`s and report back with window messages:
- One operation at a time: the buttons are inactive while `m_busy` is set, and scans wait for it
- Questions from a worker (password, confirmation) are sent with `SendMessage`, so the worker waits for the answer
- `Operations` guards the list of mounts with a mutex and hands out copies; everything in the window belongs to the UI thread
- Closing waits for a running operation instead of cutting it off, and for a scan out of sight
- `WM_QUERYENDSESSION` is refused with a reason while an operation runs or a volume is connected for writing, so Windows asks before it shuts down

### Password Security

- Passwords are collected via a modal dialog with `ES_PASSWORD` style (masked until "Show password" is checked), key files are read in the app
- They reach `cryptsetup` through stdin only, never a command line, the log or a file; not even their length is logged
- The app overwrites its copies in memory after use, as far as it controls them

## Requirements for Target System

- **Windows 11** (or Windows 10 2004+) with WSL2 enabled
- At least one WSL2 Linux distribution installed (`wsl --list -v`)
- `cryptsetup` and `lvm2` in the distribution for LUKS and LVM volumes; the app offers to install them

## License

[MIT](LICENSE)
