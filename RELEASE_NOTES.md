A connection wizard for those who do not want to know what a partition is, right-to-left windows, and a build script that finds or installs what it needs.

## Features

- **Connection wizard** — the blue button at the top opens a disk in three steps: which disk, which partition, only view the files or also change them. An answer to each is selected already, and the last page opens the files and ejects the disk. Available in all 20 languages.

- **Right-to-left layout everywhere** — in Arabic every window, dialog and message is now mirrored, not just the main window.

## Fixes

- **Paths, sizes and drive letters in Arabic** keep their order inside a sentence. The log, the mount point and the password always read from left to right.

## Security

- **Password length** — the log no longer shows how much data was sent to a command, which gave away about how long the password is. The password itself was never logged.

- **Password in memory** — the app overwrites its temporary copies after use.

## Improvements

- **About** has moved out of the settings to a button of its own, marked **!**.

- **Build it yourself** — `build.bat` checks the source code, the C++ compiler and the Windows SDK, and offers to install what is missing from Microsoft. Nothing is downloaded without your yes.

- **Any Visual Studio** from 2019 on works, the Build Tools included, wherever it is installed.

- **Failed builds** are reported as failed and leave no old `wslpm.exe` behind.

- **`build.bat` runs on GitHub** with every build, so it keeps working on a clean machine.
