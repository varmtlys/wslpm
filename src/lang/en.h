// English. In the order of the Str enum in i18n.h; the arguments (%s, %d) keep their order too.
const wchar_t* const kEn[] = {
    // window
    L"Disks",
    L"Refresh",
    L"Compact WSL image",
    L"Settings",
    L"Log",
    L"Copy",

    // disk and volume rows
    L"Connect",
    L"Disconnect",
    L"Open",
    L"Eject",
    L"Partition %d, %s",
    L"Entire disk, %s",
    L"Encrypted, the password is asked for when connecting",
    L"Drive %s: in Windows",
    L"Connected at %s",
    L"Connected at %s, read only",
    L"Service partitions: %d",
    L"The system disk is hidden, it cannot be connected",
    L"Plug in a disk and it will show up here",
    L"Connected earlier",

    // connect options
    L"Read only",
    L"Open in Explorer",
    L"More options",
    L"Volume type:",
    L"Auto",
    L"Mount point:",
    L"automatic",
    L"Distribution:",

    // connection wizard
    L"Connection wizard",
    L"Step %d of 3",
    L"Which disk do you want to open?",
    L"Is your disk not in the list? Plug it in and it will show up here by itself.",
    L"Which partition has your files?",
    L"If you are not sure, keep the selected one.",
    L"What do you want to do with the files?",
    L"View and copy",
    L"Safe: nothing on the disk changes",
    L"View, copy and change",
    L"If you need to save files to this disk or delete some",
    L"This can take a few minutes. If the partition is encrypted, you will be asked for its password.",
    L"Done, your files are ready",
    L"Press \"%s\" to see the files.",
    L"When you have finished, come back here and press \"%s\". Unplug the disk only after that.",
    L"Next",
    L"Back",

    // settings window
    L"wslpm settings",
    L"Language",
    L"Theme",
    L"System",
    L"Dark",
    L"Light",
    L"About",
    L"Close",

    // status line
    L"Ready",
    L"Refreshing disks...",
    L"Connecting...",
    L"Disconnecting...",
    L"Compacting '%s' (%s)...",
    L"Cancelled",
    L"Restored %d mount(s) from a previous session",
    L"Could not read the list of disks. Press Refresh to try again",

    // message box titles
    L"Error",
    L"Confirm",
    L"WSL2 not found",
    L"LUKS password",
    L"Operation in progress",

    // prompts and messages
    L"WSL2 with a Linux distribution was not found.\n\n"
        L"Install it with:  wsl --install\n"
        L"then restart this application.",
    L"This is a system or boot disk. Attaching it to WSL would take it away from Windows\n"
        L"and can crash the system. Mounting is blocked.",
    L"Enter a valid mount point: an absolute path like /mnt/data, without spaces, quotes, \"..\" or backslashes.",
    L"Mount point %s is already in use",
    L"Enter the password to unlock the LUKS container:",
    L"Wrong password or key. Try again:",
    L"Show password",
    L"Key file...",
    L"Could not read the key file",
    L"This volume needs %s, which is missing in %s.\n\n"
        L"Install it now? The internet is required.",
    L"Windows uses this disk: %s.\n\n"
        L"The entire disk goes to WSL, and these drives disappear from Windows until the volume is disconnected.\n\n"
        L"Continue?",
    L"Some volumes are still connected.\n\n"
        L"Yes — disconnect them and exit\n"
        L"No — leave them connected and exit",
    L"An operation is still running.\n\n"
        L"Close the window as soon as it finishes?",
    L"Volumes are connected for writing. Disconnect them first, or data may be lost.",
    L"Disconnect all volumes first: compaction shuts down WSL entirely.",
    L"Docker Desktop is running, and it lives in WSL.\n\n"
        L"Compaction shuts WSL down: every container will stop, and Docker may keep its image busy. It is better to quit Docker Desktop first.\n\n"
        L"Stop the containers and continue?",
    L"No WSL images found.",
    L"This image is sparse: WSL gives the unused space back to Windows by itself, and diskpart cannot compact it.",
    L"Select a WSL image to compact (all WSL distributions will be shut down):",
    L"Compact",
    L"OK",
    L"Cancel",
    L"The disk was attached, but it could not be told for sure which device it is inside WSL. Unplug other disks of the same size and try again.",
    L"Failed to register the window class",
    L"Failed to create the window",

    // operation results
    L"Access denied. Administrator privileges are required.",
    L"The disk could not be given back to Windows:\n"
        L"%s",
    L"Disk safely ejected",
    L"Windows did not let the disk go: some program is still using it. Close it and try again.",
    L"Could not install %s in %s:\n"
        L"%s",
    L"Volume connected at %s",
    L"Mounted read-only with the legacy ntfs driver (the kernel has no ntfs3)",
    L"Mount error: %s",
    L"The folder %s in WSL is not empty, and the volume would hide its files. Choose another mount point under More options.",
    L"exit code %d",
    L"WSL did not answer in time",
    L"cryptsetup error: %s",
    L"LVM volume group not found",
    L"No logical volumes found",
    L"Mounted %d of %d logical volumes",
    L"The volume %s is in use. Close the files and windows opened from it and try again.\n\n"
        L"The disk is still connected, do not unplug it.",
    L"The volume was unmounted, but its container is still open:\n"
        L"%s",
    L"Volume disconnected",
    L"VHDX file not found: %s",
    L"wsl --shutdown failed",
    L"Failed to create the temporary script file",
    L"diskpart could not compact the image:\n"
        L"%s",
    L"VHDX compacted: %s → %s (saved %s)",
};
