v1.3.0

  Safety release: read only no longer replays journals, risky steps ask first, and connecting works when WSL prints warnings

Features

Volume labels are shown in the list, for ext4, xfs, btrfs and LUKS2.

The password dialog has a Show password checkbox.

Only one copy of the app runs at a time. Starting it again brings the open window to the front.

Windows waits with a shutdown or restart while an operation is running or a volume is connected for writing, and shows the reason.

Before a disk with drive letters is given to WSL, the app names the letters that will disappear from Windows and asks.

Text stays crisp on displays scaled above 100%.

Fixes

Read only no longer writes to the disk. Linux replays the journal of ext4, xfs and btrfs even on a read-only mount, and this is now switched off.

Connecting no longer fails when `wsl.exe` prints a warning, for example about a proxy or a VPN.

Time limits work: a command that hangs is ended together with everything it started. Compaction has no limit any more, so a large image is not cut off half way.

Files on NTFS, exFAT and FAT volumes connected for writing can be changed from Explorer when the default user of the distribution is not root.

A failed look at the disks no longer shows as an empty list. The last list stays and the status line says what happened.

A new disk that gets the number of one pulled out earlier is no longer shown as connected.

A volume is not mounted over a folder that has files in it.

Compaction checks for connected volumes again right before WSL is shut down, and refuses a sparse image before anything is stopped.

WSL 1 distributions, which cannot mount disks, are no longer offered.

Security

Libraries are loaded from `System32` only. Before, a DLL lying next to the exe would have run with administrator rights.

PowerShell commands use the modules that come with Windows, and the `diskpart` script cannot be swapped before it runs.

Improvements

The empty folder made for a volume under `/mnt` is removed after disconnecting.

The tests run on GitHub with every build.

Upgrade notes

A disk that was not unmounted cleanly may lack its latest changes when connected read only. Connect it for writing once to bring them in.
