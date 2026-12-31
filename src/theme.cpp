#include "theme.h"

#include <dwmapi.h>
#include <uxtheme.h>

#include "i18n.h"

namespace Theme {
namespace {

// Undocumented uxtheme entry points, by ordinal. They are how every dark mode
// win32 app gets dark controls and menus; if they are missing the app stays light
// everywhere except what it paints itself.
enum class AppMode { Default = 0, AllowDark = 1, ForceDark = 2, ForceLight = 3 };
using SetPreferredAppMode_t = AppMode (WINAPI*)(AppMode);
using FlushMenuThemes_t = void (WINAPI*)();
using AllowDarkModeForWindow_t = bool (WINAPI*)(HWND, bool);

HMODULE uxtheme() {
    static HMODULE ux = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    return ux;  // kept loaded on purpose, the dark controls need it for good
}

// Without this the DarkMode_* themes below are ignored for a window's children.
void allowDark(HWND hwnd) {
    static auto fn = []() -> AllowDarkModeForWindow_t {
        HMODULE ux = uxtheme();
        return ux ? (AllowDarkModeForWindow_t)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(133)) : nullptr;
    }();
    if (fn) fn(hwnd, true);
}

constexpr DWORD kDwmUseDarkMode = 20;       // DWMWA_USE_IMMERSIVE_DARK_MODE
constexpr DWORD kDwmCornerPreference = 33;  // DWMWA_WINDOW_CORNER_PREFERENCE
constexpr DWORD kCornerRound = 2;           // DWMWCP_ROUND

const Palette kLight{
    RGB(243,243,243), RGB(255,255,255), RGB(234,234,238),
    RGB(26,26,26),    RGB(96,96,96),    RGB(210,210,214),
    RGB(0,95,184),    RGB(255,255,255),
    RGB(251,251,251), RGB(226,226,230),
    RGB(15,110,50),
};

const Palette kDark{
    RGB(32,32,32),    RGB(37,37,37),    RGB(45,45,45),
    RGB(240,240,240), RGB(160,160,160), RGB(60,60,60),
    RGB(0,120,215),   RGB(255,255,255),
    RGB(59,59,59),    RGB(72,72,72),
    RGB(108,203,95),
};

enum { kSystem, kDarkMode, kLightMode };
int g_mode = kSystem;
std::wstring g_code = L"system";

HBRUSH g_window = nullptr, g_surface = nullptr, g_toolbar = nullptr;
bool g_darkCached = false;
bool g_haveBrushes = false;

void refreshBrushes(bool isDark) {
    if (g_haveBrushes && g_darkCached == isDark) return;
    for (HBRUSH b : { g_window, g_surface, g_toolbar })
        if (b) DeleteObject(b);
    const Palette& p = isDark ? kDark : kLight;
    g_window  = CreateSolidBrush(p.window);
    g_surface = CreateSolidBrush(p.surface);
    g_toolbar = CreateSolidBrush(p.toolbar);
    g_darkCached = isDark;
    g_haveBrushes = true;
}

const wchar_t* const kModes[] = { L"system", L"dark", L"light", nullptr };

}  // namespace

void setMode(const std::wstring& code) {
    g_mode = code == L"dark" ? kDarkMode : code == L"light" ? kLightMode : kSystem;
    g_code = kModes[g_mode];
}

const std::wstring& mode() { return g_code; }

const wchar_t* const* modes() { return kModes; }

const wchar_t* modeName(size_t i) {
    const Str ids[] = { S_THEME_SYSTEM, S_THEME_DARK, S_THEME_LIGHT };
    return i < 3 ? tr(ids[i]) : L"";
}

bool dark() {
    if (g_mode == kDarkMode) return true;
    if (g_mode == kLightMode) return false;
    DWORD value = 1;  // the key is missing on older windows, which is light
    DWORD size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value == 0;
}

const Palette& palette() { return dark() ? kDark : kLight; }

HBRUSH windowBrush()  { refreshBrushes(dark()); return g_window; }
HBRUSH surfaceBrush() { refreshBrushes(dark()); return g_surface; }
HBRUSH toolbarBrush() { refreshBrushes(dark()); return g_toolbar; }

void initProcess() {
    HMODULE ux = uxtheme();
    if (!ux) return;
    auto setPreferred = (SetPreferredAppMode_t)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(135));
    auto flush = (FlushMenuThemes_t)(void*)GetProcAddress(ux, MAKEINTRESOURCEA(136));
    // Forcing the mode is what makes the message boxes and combo drop-downs dark on
    // a light system when the user asked for dark.
    const AppMode want = g_mode == kDarkMode    ? AppMode::ForceDark
                       : g_mode == kLightMode   ? AppMode::ForceLight
                                                : AppMode::AllowDark;
    if (setPreferred) setPreferred(want);
    if (flush) flush();
}

void applyWindow(HWND hwnd) {
    allowDark(hwnd);
    const BOOL on = dark() ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, kDwmUseDarkMode, &on, sizeof(on));
    const DWORD corner = kCornerRound;  // ignored before windows 11
    DwmSetWindowAttribute(hwnd, kDwmCornerPreference, &corner, sizeof(corner));
}

void applyControl(HWND ctrl, bool isInput) {
    if (!ctrl) return;
    allowDark(ctrl);
    if (!dark()) {
        SetWindowTheme(ctrl, nullptr, nullptr);  // back to the plain light theme
        return;
    }
    // CFD is what the shell uses for dark edit and combo boxes, Explorer for the
    // rest: checkbox glyphs, buttons, scrollbars.
    SetWindowTheme(ctrl, isInput ? L"DarkMode_CFD" : L"DarkMode_Explorer", nullptr);
}

int messageBox(HWND owner, const wchar_t* text, const wchar_t* title, UINT flags) {
    return MessageBoxW(owner, text, title, flags | (rtl() ? MB_RTLREADING | MB_RIGHT : 0));
}

HBRUSH dlgCtlColor(HDC hdc, UINT msg) {
    const Palette& p = palette();
    switch (msg) {
    case WM_CTLCOLORDLG:
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORBTN:
        SetTextColor(hdc, p.text);
        SetBkColor(hdc, p.window);
        return windowBrush();
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
        SetTextColor(hdc, p.text);
        SetBkColor(hdc, p.surface);
        return surfaceBrush();
    }
    return nullptr;
}

int textWidth(HFONT font, const wchar_t* text) {
    if (!text || !*text) return 0;
    HDC dc = GetDC(nullptr);
    HFONT old = (HFONT)SelectObject(dc, font);
    SIZE sz{};
    GetTextExtentPoint32W(dc, text, (int)wcslen(text), &sz);
    SelectObject(dc, old);
    ReleaseDC(nullptr, dc);
    return sz.cx;
}

}  // namespace Theme
