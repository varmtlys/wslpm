#pragma once
#include <windows.h>

#include <string>

namespace Theme {

    // ── Layout ───────────────────────────────────────────
    constexpr int WIN_W     = 860;
    constexpr int WIN_H     = 600;
    constexpr int BAR_H     = 46;   // header, options and status bands
    constexpr int BTN_H     = 30;
    constexpr int GAP       = 6;
    constexpr int MARGIN    = 14;
    constexpr int LOG_H     = 170;

    // ── Palette ──────────────────────────────────────────

    // Windows 11 flavoured, one struct per mode.
    struct Palette {
        COLORREF window;    // page background
        COLORREF surface;   // edit, list and combo background
        COLORREF toolbar;   // header and status bands, disk rows
        COLORREF text;
        COLORREF hint;      // secondary text, disabled captions
        COLORREF border;
        COLORREF accent, on_accent;
        COLORREF button, button_down;
        COLORREF success;   // a connected volume
    };

    // "system" follows AppsUseLightTheme, "dark" and "light" force one.
    // Anything else is taken as "system".
    void setMode(const std::wstring& code);
    const std::wstring& mode();
    const wchar_t* const* modes();       // "system", "dark", "light", nullptr
    const wchar_t* modeName(size_t i);   // translated, for the picker

    // Follows the mode above, re-reading the system setting every time when that
    // is what the mode says: it can change while the app runs.
    bool dark();
    const Palette& palette();

    // Cached brushes, valid until the mode changes.
    HBRUSH windowBrush();
    HBRUSH surfaceBrush();
    HBRUSH toolbarBrush();

    // Lets the process use the dark controls and the dark popup menu.
    void initProcess();

    // Dark title bar and rounded corners on a top level window.
    void applyWindow(HWND hwnd);

    // Dark scrollbars, borders and glyphs for one child control.
    void applyControl(HWND ctrl, bool isInput);

    // WM_CTLCOLOR* reply for our modal dialogs (DefDlgProc paints them).
    HBRUSH dlgCtlColor(HDC hdc, UINT msg);

    // MessageBoxW that is laid out in the direction of the language
    int messageBox(HWND owner, const wchar_t* text, const wchar_t* title, UINT flags);

    // Width in pixels of text in the given font, for label columns that have to
    // fit whatever the translation is.
    int textWidth(HFONT font, const wchar_t* text);
}
