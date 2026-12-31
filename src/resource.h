#pragma once

#define IDI_APP                  1

// Shown in the settings window and in the properties of the exe: change both for a release
#define APP_VERSION              "1.4.0"
#define APP_VERSION_NUM          1,4,0,0
#define APP_AUTHOR               "Ildar Latypov"
#define APP_URL                  "https://github.com/varmtlys/wslpm"

// ── Control IDs ──────────────────────────────────────────

#define IDC_LIST                 1001

// Header
#define IDC_BTN_REFRESH          1050
#define IDC_BTN_COMPACT          1052
#define IDC_PROGRESS             1053
#define IDC_BTN_SETTINGS         1054
#define IDC_BTN_WIZARD           1055
#define IDC_BTN_ABOUT            1056

// Connect options
#define IDC_CHECK_READONLY       1035
#define IDC_CHECK_OPEN           1034
#define IDC_BTN_ADVANCED         1036
#define IDC_COMBO_TYPE           1010
#define IDC_EDIT_MOUNTPOINT      1030
#define IDC_COMBO_DISTRO         1033

// Status line and log
#define IDC_STATUS               1060
#define IDC_EDIT_LOG             1070
#define IDC_BTN_COPY_LOG         1071
#define IDC_BTN_LOG              1072

// Actions of a list row, not control ids
#define CMD_CONNECT              1101
#define CMD_OPEN                 1102
#define CMD_DISCONNECT           1103
#define CMD_EJECT                1104
#define CMD_TOGGLE_HIDDEN        1105

// Password dialog
#define IDD_DIALOG_PASSWORD      2000
#define IDC_EDIT_PWD_INPUT       2001
#define IDC_STATIC_TEXT          2002
#define IDC_BTN_KEYFILE          2003
#define IDC_CHECK_SHOW           2004

// Compact dialog
#define IDD_DIALOG_COMPACT       2100
#define IDC_LIST_IMAGES          2101
#define IDC_STATIC_COMPACT_INFO  2103

// Settings dialog
#define IDD_DIALOG_SETTINGS      2200
#define IDC_LBL_LANGUAGE         2201
#define IDC_COMBO_LANGUAGE       2202
#define IDC_LBL_THEME            2203
#define IDC_COMBO_THEME          2204

// About dialog
#define IDD_DIALOG_ABOUT         2210
#define IDC_LINK_ABOUT           2211

// Wizard
#define IDD_DIALOG_WIZARD        2300
#define IDC_WIZ_STEP             2301
#define IDC_WIZ_TITLE            2302
#define IDC_WIZ_TEXT             2303
#define IDC_WIZ_LIST             2304
#define IDC_WIZ_PROGRESS         2305
#define IDC_WIZ_BACK             2306

#define IDT_RESCAN               1

// ── Custom window messages ───────────────────────────────
#define WM_APP_DISKS_LOADED      (WM_APP + 1)
#define WM_APP_DISTROS_LOADED    (WM_APP + 2)
#define WM_APP_SCAN_DONE         (WM_APP + 3)
#define WM_APP_OP_DONE           (WM_APP + 4)
#define WM_APP_OPEN_VOLUME       (WM_APP + 5)
#define WM_APP_COMMAND_LOG       (WM_APP + 6)
#define WM_APP_PROGRESS          (WM_APP + 8)
#define WM_APP_PREFS_CHANGED     (WM_APP + 9)
#define WM_APP_RETRANSLATE       (WM_APP + 10)
// Sent, not posted: a worker thread waits for the answer
#define WM_APP_ASK_KEY           (WM_APP + 11)
#define WM_APP_CONFIRM           (WM_APP + 12)
