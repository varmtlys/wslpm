Safety release: read only no longer replays journals, risky steps ask first, and connecting works when WSL prints warnings.

## Features

- **Volume labels** are shown in the list, for ext4, xfs, btrfs and LUKS2.

- **Show password** — a new checkbox in the LUKS password dialog.

- **One copy at a time** — starting the app again brings the open window to the front.

- **Shutdown guard** — Windows waits with a shutdown or restart while an operation is running or a volume is connected for writing, and shows the reason.

- **Drive letters** — before a disk with drive letters is given to WSL, the app names the letters that will disappear from Windows and asks.

- **Crisp text** on displays scaled above 100%.

## Fixes

- **Read only no longer replays the journal** — Linux does it for ext4, xfs and btrfs even on a read-only mount, and that writes to the disk. It is now switched off.

- **Warnings of `wsl.exe`**, for example about a proxy or a VPN, no longer make connecting fail.

- **Time limits work** — a command that hangs is ended together with everything it started. Compaction has no limit any more, so a large image is not cut off half way.

- **Writing from Explorer** — files on NTFS, exFAT and FAT volumes connected for writing can be changed when the default user of the distribution is not root.

- **Failed look at the disks** — it no longer shows as an empty list. The last list stays and the status line says what happened.

- **Reused disk numbers** — a new disk that gets the number of one pulled out earlier is no longer shown as connected.

- **Folders with files** — a volume is not mounted over them.

- **Compaction** checks for connected volumes again right before WSL is shut down, and refuses a sparse image before anything is stopped.

- **WSL 1 distributions**, which cannot mount disks, are no longer offered.

## Security

- **Libraries are loaded from `System32` only** — before, a DLL lying next to the exe would have run with administrator rights.

- **PowerShell and `diskpart`** — commands use the PowerShell modules that come with Windows, and the `diskpart` script cannot be swapped before it runs.

## Improvements

- **Cleaner `/mnt`** — the empty folder made for a volume is removed after disconnecting.

- **Tests** run on GitHub with every build.

## Upgrade notes

- A disk that was not unmounted cleanly may lack its **latest changes** when connected read only. Connect it for writing once to bring them in.
