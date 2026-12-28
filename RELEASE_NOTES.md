v1.2.0

Features

The interface now speaks 20 languages. New are German, French, Portuguese, Italian, Polish, Ukrainian, Dutch, Turkish, Czech, Swedish, Indonesian, Vietnamese and Hindi. The language is picked in Settings, and Auto follows the Windows UI language.

Fixes

A volume that was left connected is shown under its own disk after the app is started again, with Open and Disconnect. Before, it could end up under Connected earlier. Windows does not see what is on a disk attached to WSL, so its partitions and file systems are now read from the Linux side.

If two attached disks have the same size, the app does not guess which one a volume is on: the volume stays under Connected earlier and can still be disconnected.

Connect, Disconnect and Eject stay inactive until the first look at WSL is finished, so a disk whose volumes are not known yet cannot be taken away.
