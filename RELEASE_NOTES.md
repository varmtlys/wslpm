v1.1.0

  The window is now a single list of disks and volumes with the buttons right in the rows, and connecting needs no settings: the volume type, the device inside WSL and the mount point are worked out automatically

Features

One list shows every disk with its volumes underneath, each with its own Connect, Open and Disconnect button. Disks appear and disappear as they are plugged in, the system disk is hidden and service partitions are folded away.

The type of every volume is read before anything is connected, so an encrypted one is recognised at once. The LUKS password or key file is asked for only when it is needed, with another try after a typo.

LUKS and LVM can be nested in each other. If `cryptsetup` or `lvm2` is missing in the distribution, the app offers to install it.

The interface speaks English, Spanish, Russian, Chinese, Japanese, Korean and Arabic, and has System, Light and Dark themes. Both are picked in the new Settings window and apply at once.

Docker's data image is now in the list of images that can be compacted. If Docker Desktop is running, the app warns that its containers will stop.

The app has its own icon, and the Settings window shows the version, the author and a link to the repository.

Fixes

Read only is now really read only: the disk is attached with `wsl --mount --bare`, while before `wsl.exe` could mount the partition read-write first.

Disconnect closes the LVM group and the LUKS container and gives the disk back to Windows. A volume in use stays connected and the app says so, instead of reporting success after a lazy unmount.

Two disks of the same size are no longer mixed up: partitions are matched by their offset, and if the disk cannot be told for sure, the app refuses instead of guessing.

A failed compaction no longer leaves the image attached to Windows.

Security

The sudo password is no longer asked for or kept in memory: commands run as root through `wsl -u root`.

LUKS passwords and key files reach `cryptsetup` through stdin only and never appear in a command line or in the log.

Improvements

Compaction uses `fstrim` instead of filling the free space with zeros, so the image does not grow before it shrinks.

Only a POSIX `sh` is needed inside the distribution, so Alpine works too.

Closing the window waits for a running operation and offers to disconnect the volumes that are still connected.

Docs

The project is now distributed under the MIT license.

Upgrade notes

The default mount point of a partition is now `/mnt/disk<N>p<P>` instead of `/mnt/disk<N>`. Another one can be set under More options.

Explorer shortcuts (`.lnk`) and the Unmount All button are gone: a volume opens in Explorer right after connecting, and all volumes can be disconnected when the app is closed.
