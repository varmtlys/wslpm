#pragma once

#include <string>

// Every string the user can see. Each language has a file of its own in lang/, with one
// string per id in this order.
// The command log stays English on purpose: it holds the commands themselves.
enum Str {
    // window
    S_DISKS, S_REFRESH, S_COMPACT_VHDX, S_SETTINGS, S_COMMAND_LOG, S_COPY,

    // disk and volume rows
    S_CONNECT, S_DISCONNECT, S_OPEN, S_EJECT, S_VOLUME_PART, S_VOLUME_DISK, S_DETAIL_LUKS,
    S_DETAIL_LETTER, S_DETAIL_MOUNTED, S_DETAIL_MOUNTED_RO, S_NOTE_HIDDEN, S_NOTE_SYSTEM,
    S_NOTE_EMPTY, S_GROUP_OTHER,

    // connect options
    S_READ_ONLY, S_OPEN_AFTER, S_ADVANCED, S_VOLUME_TYPE, S_TYPE_AUTO, S_MOUNT_POINT, S_MP_AUTO,
    S_DISTRIBUTION,

    // connection wizard
    S_WIZARD, S_WIZ_STEP, S_WIZ_DISK, S_WIZ_DISK_TEXT, S_WIZ_VOLUME, S_WIZ_UNSURE, S_WIZ_ACCESS,
    S_WIZ_READ, S_WIZ_READ_TEXT, S_WIZ_WRITE, S_WIZ_WRITE_TEXT, S_WIZ_WAIT, S_WIZ_DONE,
    S_WIZ_DONE_OPEN, S_WIZ_DONE_EJECT, S_WIZ_NEXT, S_WIZ_BACK,

    // settings window
    S_SETTINGS_TITLE, S_LANGUAGE, S_THEME, S_THEME_SYSTEM, S_THEME_DARK, S_THEME_LIGHT,
    S_ABOUT, S_CLOSE,

    // status line
    S_STATUS_READY, S_STATUS_REFRESHING, S_STATUS_CONNECTING, S_STATUS_DISCONNECTING,
    S_STATUS_COMPACTING, S_STATUS_CANCELLED, S_STATUS_RESTORED_MOUNTS, S_STATUS_SCAN_FAILED,

    // message box titles
    S_T_ERROR, S_T_CONFIRM, S_T_WSL_MISSING, S_T_LUKS, S_T_OP_RUNNING,

    // prompts and messages
    S_WSL_MISSING_BODY, S_SYSTEM_DISK_BLOCKED, S_BAD_MOUNT_POINT, S_MOUNT_POINT_IN_USE,
    S_LUKS_PROMPT, S_LUKS_RETRY, S_LUKS_SHOW, S_LUKS_KEYFILE, S_KEYFILE_FAILED, S_INSTALL_TOOLS,
    S_DISK_LEAVES_WINDOWS,
    S_CLOSE_HAS_MOUNTS, S_CLOSE_OP_RUNNING, S_SHUTDOWN_BLOCKED, S_COMPACT_NEED_UNMOUNT, S_COMPACT_DOCKER,
    S_COMPACT_NO_IMAGES, S_COMPACT_SPARSE, S_COMPACT_PICK, S_COMPACT_OK, S_BTN_OK, S_CANCEL,
    S_DEVICE_NOT_FOUND,
    S_ERR_REGISTER_CLASS, S_ERR_CREATE_WINDOW,

    // operation results
    S_OP_ACCESS_DENIED, S_OP_DETACH_FAILED, S_OP_EJECTED, S_OP_EJECT_FAILED, S_OP_TOOLS_FAILED,
    S_OP_MOUNTED_AT, S_OP_NTFS_FALLBACK, S_OP_MOUNT_ERROR, S_OP_FOLDER_NOT_EMPTY, S_OP_EXIT_CODE,
    S_OP_TIMED_OUT, S_OP_CRYPTSETUP_ERROR,
    S_OP_VG_NOT_FOUND, S_OP_LV_NOT_FOUND, S_OP_LV_MOUNTED, S_OP_UMOUNT_BUSY, S_OP_CLOSE_FAILED,
    S_OP_VOL_UNMOUNTED, S_OP_VHDX_MISSING, S_OP_SHUTDOWN_FAILED, S_OP_TEMP_FAILED,
    S_OP_DISKPART_FAILED, S_OP_COMPACTED,

    S_COUNT
};

// A code from languageCode(). Anything else means "auto": the Windows UI language, or
// English when there is no translation for it.
void setLanguage(const std::wstring& code);
const std::wstring& language();
const wchar_t* tr(Str id);
bool rtl();  // the language is written from right to left, the windows mirror themselves

// Keeps names, sizes and paths together inside a text that is read from right to left
std::wstring ltr(const std::wstring& s);

// For the language picker, "auto" first
const wchar_t* languageCode(size_t index);  // nullptr past the last one
const wchar_t* languageName(size_t index);

// tr(id) with printf style arguments filled in.
std::wstring trf(Str id, ...);
