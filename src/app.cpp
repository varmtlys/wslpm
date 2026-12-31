#include "app.h"
#include "prefs.h"
#include <windowsx.h>
#include <dbt.h>
#include <algorithm>
#include <thread>
#include <memory>
#include <commctrl.h>
#include <commdlg.h>
#include <uxtheme.h>

static void ThemeDialog(HWND hDlg);  // defined next to the settings window

// ── Helpers ──────────────────────────────────────────────

static HWND MakeControl(HWND parent, HINSTANCE hi, const wchar_t* cls, const std::wstring& text,
                        DWORD style, UINT id, HFONT font, DWORD exStyle = 0) {
    HWND hw = CreateWindowExW(exStyle, cls, text.c_str(), WS_CHILD | WS_VISIBLE | style,
                              0, 0, 10, 10, parent, (HMENU)(UINT_PTR)id, hi, nullptr);
    SendMessageW(hw, WM_SETFONT, (WPARAM)font, TRUE);
    return hw;
}

static std::wstring ControlText(HWND ctl) {
    const int len = GetWindowTextLengthW(ctl);
    std::wstring s((size_t)len + 1, 0);
    GetWindowTextW(ctl, s.data(), len + 1);
    s.resize(len);
    return s;
}

static bool IsInputControl(HWND h) {
    wchar_t cls[64] = {};
    GetClassNameW(h, cls, 64);
    return !lstrcmpiW(cls, L"EDIT") || !lstrcmpiW(cls, L"COMBOBOX") || !lstrcmpiW(cls, L"ComboLBox");
}

// Volume types that can be forced; the first entry is "detect"
static const wchar_t* const kTypes[] = { L"", L"luks", L"lvm", L"ext4", L"xfs", L"btrfs", L"ntfs", L"exfat", L"vfat" };

// ── Register & Create ────────────────────────────────────

bool AppWindow::Register(HINSTANCE hInst) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr; // we paint ourselves
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(IDI_APP));
    return RegisterClassExW(&wc) != 0;
}

bool AppWindow::Create(HINSTANCE hInst) {
    m_hInst = hInst;
    int sx = GetSystemMetrics(SM_CXSCREEN), sy = GetSystemMetrics(SM_CYSCREEN);
    m_hwnd = CreateWindowExW(rtl() ? (WS_EX_LAYOUTRTL | WS_EX_RTLREADING) : 0, CLASS_NAME,
        L"WSL Partition Manager",
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        (sx - Theme::WIN_W) / 2, (sy - Theme::WIN_H) / 2,
        Theme::WIN_W, Theme::WIN_H,
        nullptr, nullptr, hInst, this);
    if (!m_hwnd) return false;
    ShowWindow(m_hwnd, SW_SHOW);
    UpdateWindow(m_hwnd);
    return true;
}

// ── WndProc ──────────────────────────────────────────────

LRESULT CALLBACK AppWindow::WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    AppWindow* self;
    if (msg == WM_NCCREATE) {
        auto cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        self = reinterpret_cast<AppWindow*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)self);
        self->m_hwnd = hwnd;
    } else {
        self = reinterpret_cast<AppWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    if (self) return self->handleMsg(msg, wp, lp);
    return DefWindowProcW(hwnd, msg, wp, lp);
}

struct KeyRequest { bool retry; std::string key; };

LRESULT AppWindow::handleMsg(UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE:     onCreate(); return 0;
    case WM_SIZE:       if (wp != SIZE_MINIMIZED) layout(); return 0;
    case WM_COMMAND:    onCommand(LOWORD(wp), HIWORD(wp)); return 0;
    case WM_SETFOCUS:   SetFocus(m_list); return 0;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO*)lp)->ptMinTrackSize = { 800, 520 };
        return 0;
    case WM_DRAWITEM: {
        auto* dis = (DRAWITEMSTRUCT*)lp;
        if (dis->CtlType == ODT_LISTBOX) drawRow(dis); else drawButton(dis);
        return TRUE;
    }
    case WM_MEASUREITEM: {
        auto* mi = (MEASUREITEMSTRUCT*)lp;
        const auto kind = mi->itemID < m_rows.size() ? m_rows[mi->itemID].kind : Row::Note;
        mi->itemHeight = kind == Row::Disk ? 46 : kind == Row::Volume ? 54 : 32;
        return TRUE;
    }
    case WM_ERASEBKGND: {
        RECT rc; GetClientRect(m_hwnd, &rc);
        FillRect((HDC)wp, &rc, Theme::windowBrush());
        RECT band = rc; band.bottom = Theme::BAR_H;
        FillRect((HDC)wp, &band, Theme::toolbarBrush());
        band = rc; band.top = rc.bottom - Theme::BAR_H;
        FillRect((HDC)wp, &band, Theme::toolbarBrush());
        return 1;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    case WM_CTLCOLORBTN:
        return (LRESULT)onCtlColor((HDC)wp, (HWND)lp, msg);
    case WM_SETTINGCHANGE:
        // The system switched light/dark: only the "system" theme follows it
        if (lp && Theme::mode() == L"system" && lstrcmpiW((const wchar_t*)lp, L"ImmersiveColorSet") == 0)
            rebuildControls();
        break;
    case WM_APP_PREFS_CHANGED:  // the settings dialog picked a language or theme
        rebuildControls();
        return 0;
    case WM_DEVICECHANGE:
        // Comes in bursts while a disk is being set up
        if (wp == DBT_DEVNODES_CHANGED) SetTimer(m_hwnd, IDT_RESCAN, 1500, nullptr);
        return TRUE;
    case WM_TIMER:
        KillTimer(m_hwnd, wp);
        scan();
        return 0;
    case WM_APP_DISKS_LOADED:
        if (m_scanFailed != !lp) setStatus(tr(lp ? S_STATUS_READY : S_STATUS_SCAN_FAILED));
        m_scanFailed = !lp;
        if (lp) onDisksLoaded(std::move(*std::unique_ptr<std::vector<DiskInfo>>((std::vector<DiskInfo>*)lp)));
        return 0;
    case WM_APP_DISTROS_LOADED: {
        std::unique_ptr<std::vector<std::pair<std::wstring, bool>>> distros((std::vector<std::pair<std::wstring, bool>>*)lp);
        // Once there were some, an empty answer is a failure to answer
        if (*distros != m_distros && !distros->empty()) { m_distros = std::move(*distros); fillDistros(); }
        if (m_distros.empty() && !m_scanned)
            MessageBoxW(m_hwnd, tr(S_WSL_MISSING_BODY), tr(S_T_WSL_MISSING), MB_ICONERROR);
        return 0;
    }
    case WM_APP_SCAN_DONE:
        m_scanning = false;
        if (!m_scanned && !m_scanFailed) setStatus(wp ? trf(S_STATUS_RESTORED_MOUNTS, (int)wp) : tr(S_STATUS_READY));
        m_scanned = true;
        EnableWindow(m_btnCompact, !m_busy);
        rebuildRows();
        if (m_scanAgain && !m_busy) scan();
        return 0;
    case WM_APP_OP_DONE: {
        std::unique_ptr<std::wstring> text((std::wstring*)lp);
        setBusy(false);
        setStatus(text->empty() ? tr(S_STATUS_CANCELLED) : *text);
        rebuildRows();
        if (!wp) m_closeWhenIdle = false;  // stay open: there is something to deal with
        if (!wp && !text->empty()) MessageBoxW(m_hwnd, text->c_str(), tr(S_T_ERROR), MB_ICONERROR);
        if (m_closeWhenIdle) PostMessageW(m_hwnd, WM_CLOSE, 0, 0);
        else scan();
        return 0;
    }
    case WM_APP_OPEN_VOLUME: {
        std::unique_ptr<std::pair<std::wstring, std::wstring>> v((std::pair<std::wstring, std::wstring>*)lp);
        m_ops.openInExplorer(v->first, v->second);
        return 0;
    }
    case WM_APP_PROGRESS: {
        // The first percentage turns the running stripe into a real progress bar
        const LONG_PTR style = GetWindowLongPtrW(m_progress, GWL_STYLE);
        if (style & PBS_MARQUEE) {
            SendMessageW(m_progress, PBM_SETMARQUEE, FALSE, 0);
            SetWindowLongPtrW(m_progress, GWL_STYLE, style & ~PBS_MARQUEE);
        }
        SendMessageW(m_progress, PBM_SETPOS, wp, 0);
        return 0;
    }
    case WM_APP_COMMAND_LOG:
        appendLog(*std::unique_ptr<std::wstring>((std::wstring*)lp));
        return 0;
    case WM_APP_ASK_KEY:
        return DialogBoxParamW(m_hInst, MAKEINTRESOURCEW(IDD_DIALOG_PASSWORD), m_hwnd, PasswordDlgProc, lp) == IDOK;
    case WM_APP_CONFIRM:
        return MessageBoxW(m_hwnd, (const wchar_t*)lp, tr(S_T_CONFIRM),
                           MB_YESNO | (wp ? MB_ICONWARNING | MB_DEFBUTTON2 : MB_ICONQUESTION)) == IDYES;
    case WM_CLOSE: onClose(); return 0;
    case WM_QUERYENDSESSION: {  // Windows is shutting down and shows the reason to wait
        const auto mounted = m_ops.mounted();
        const bool writing = std::any_of(mounted.begin(), mounted.end(), [](const MountedVolume& v) { return !v.readOnly; });
        if (!m_busy && !writing) return TRUE;
        ShutdownBlockReasonCreate(m_hwnd, tr(m_busy ? S_T_OP_RUNNING : S_SHUTDOWN_BLOCKED));
        return FALSE;
    }
    case WM_ENDSESSION:
        if (!wp) ShutdownBlockReasonDestroy(m_hwnd);  // called off
        return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(m_hwnd, msg, wp, lp);
}

// ── Controls ─────────────────────────────────────────────

void AppWindow::onCreate() {
    // The shell UI font: it carries cyrillic and arabic, and windows links the CJK
    // glyphs into it, so one font covers every translation.
    LOGFONTW lf{};
    lf.lfHeight = -14; lf.lfWeight = FW_NORMAL; wcscpy_s(lf.lfFaceName, L"Segoe UI");
    m_font = CreateFontIndirectW(&lf);
    lf.lfWeight = FW_BOLD;
    m_fontBold = CreateFontIndirectW(&lf);
    lf.lfWeight = FW_NORMAL; lf.lfHeight = -12;
    m_fontSmall = CreateFontIndirectW(&lf);
    lf.lfHeight = -22; wcscpy_s(lf.lfFaceName, L"Segoe MDL2 Assets");
    m_fontIcon = CreateFontIndirectW(&lf);

    createControls();
    applyTheme();
    setStatus(tr(S_STATUS_REFRESHING));

    m_ops.bridge.setLogWindow(m_hwnd);
    const HWND hwnd = m_hwnd;
    m_ops.askKey = [hwnd](bool retry, std::string& key) {
        KeyRequest req{ retry, {} };
        const bool ok = SendMessageW(hwnd, WM_APP_ASK_KEY, 0, (LPARAM)&req) != 0;
        key = req.key;
        SecureZeroMemory(req.key.data(), req.key.size());
        return ok;
    };
    m_ops.confirm = [hwnd](const std::wstring& text, bool risky) {
        return SendMessageW(hwnd, WM_APP_CONFIRM, risky, (LPARAM)text.c_str()) != 0;
    };
    scan();
}

void AppWindow::createControls() {
    auto make = [&](const wchar_t* cls, const std::wstring& text, DWORD style, UINT id, DWORD ex = 0) {
        return MakeControl(m_hwnd, m_hInst, cls, text, style, id, m_font, ex);
    };
    const DWORD button = BS_OWNERDRAW | WS_TABSTOP, check = BS_AUTOCHECKBOX | WS_TABSTOP;
    const DWORD combo = CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP;

    m_lblDisks = make(L"STATIC", tr(S_DISKS), SS_LEFT | SS_CENTERIMAGE, 0);
    SendMessageW(m_lblDisks, WM_SETFONT, (WPARAM)m_fontBold, TRUE);
    m_btnRefresh  = make(L"BUTTON", tr(S_REFRESH), button, IDC_BTN_REFRESH);
    m_btnCompact  = make(L"BUTTON", tr(S_COMPACT_VHDX), button, IDC_BTN_COMPACT);
    m_btnSettings = make(L"BUTTON", tr(S_SETTINGS), button, IDC_BTN_SETTINGS);

    m_list = make(L"LISTBOX", L"", LBS_OWNERDRAWVARIABLE | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT | WS_VSCROLL | WS_TABSTOP,
                  IDC_LIST);
    SetWindowSubclass(m_list, ListProc, 0, (DWORD_PTR)this);

    m_chkRO = make(L"BUTTON", tr(S_READ_ONLY), check, IDC_CHECK_READONLY);
    m_chkOpen = make(L"BUTTON", tr(S_OPEN_AFTER), check, IDC_CHECK_OPEN);
    SendMessageW(m_chkRO, BM_SETCHECK, BST_CHECKED, 0);
    if (Prefs::read(L"OpenAfter", L"1") == L"1") SendMessageW(m_chkOpen, BM_SETCHECK, BST_CHECKED, 0);
    m_btnAdvanced = make(L"BUTTON", L"", button, IDC_BTN_ADVANCED);

    m_lblType = make(L"STATIC", tr(S_VOLUME_TYPE), SS_LEFT | SS_CENTERIMAGE, 0);
    m_comboType = make(L"COMBOBOX", L"", combo, IDC_COMBO_TYPE);
    for (auto t : kTypes) SendMessageW(m_comboType, CB_ADDSTRING, 0, (LPARAM)(*t ? t : tr(S_TYPE_AUTO)));
    SendMessageW(m_comboType, CB_SETCURSEL, 0, 0);
    m_lblMP = make(L"STATIC", tr(S_MOUNT_POINT), SS_LEFT | SS_CENTERIMAGE, 0);
    m_editMP = make(L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP, IDC_EDIT_MOUNTPOINT, WS_EX_CLIENTEDGE);
    SendMessageW(m_editMP, EM_SETCUEBANNER, TRUE, (LPARAM)tr(S_MP_AUTO));
    m_lblDistro = make(L"STATIC", tr(S_DISTRIBUTION), SS_LEFT | SS_CENTERIMAGE, 0);
    m_comboDistro = make(L"COMBOBOX", L"", combo, IDC_COMBO_DISTRO);

    m_editLog = make(L"EDIT", L"", ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL | WS_TABSTOP, IDC_EDIT_LOG);
    SendMessageW(m_editLog, EM_SETLIMITTEXT, 0, 0);  // no limit
    SendMessageW(m_editLog, EM_SETMARGINS, EC_LEFTMARGIN, Theme::MARGIN);
    m_status = make(L"STATIC", L"", SS_LEFT | SS_CENTERIMAGE | SS_NOPREFIX | SS_ENDELLIPSIS, IDC_STATUS);
    m_progress = make(PROGRESS_CLASSW, L"", PBS_SMOOTH, IDC_PROGRESS);
    SendMessageW(m_progress, PBM_SETRANGE, 0, MAKELPARAM(0, 100));
    m_btnCopy = make(L"BUTTON", tr(S_COPY), button, IDC_BTN_COPY_LOG);
    m_btnLog = make(L"BUTTON", L"", button, IDC_BTN_LOG);

    setBusy(m_busy);
    layout();
}

void AppWindow::layout() {
    if (!m_btnLog) return;  // WM_SIZE before the controls exist
    using namespace Theme;
    RECT rc; GetClientRect(m_hwnd, &rc);
    const int w = rc.right, h = rc.bottom, pad = (BAR_H - BTN_H) / 2;

    SetWindowTextW(m_btnAdvanced, (std::wstring(m_advanced ? L"▾  " : L"▸  ") + tr(S_ADVANCED)).c_str());
    SetWindowTextW(m_btnLog, (std::wstring(m_logOpen ? L"▾  " : L"▴  ") + tr(S_COMMAND_LOG)).c_str());

    auto place = [&](HWND c, int x, int y, int cw, int ch, bool show = true) {
        SetWindowPos(c, nullptr, x, y, cw, ch, SWP_NOZORDER | SWP_NOACTIVATE | (show ? SWP_SHOWWINDOW : SWP_HIDEWINDOW));
    };
    // Every control is as wide as its own text, so no translation is clipped
    auto width = [&](HWND c, int extra) { return textWidth(m_font, ControlText(c).c_str()) + extra; };
    auto placeRight = [&](HWND c, int& x, int y, bool show = true) {
        const int cw = width(c, 28);
        x -= cw;
        place(c, x, y, cw, BTN_H, show);
        x -= GAP;
    };

    int x = w - MARGIN;
    for (HWND c : { m_btnSettings, m_btnCompact, m_btnRefresh }) placeRight(c, x, pad);
    place(m_lblDisks, MARGIN, pad, max(0, x - MARGIN), BTN_H);

    int bottom = h - BAR_H;
    x = w - MARGIN;
    placeRight(m_btnLog, x, bottom + pad);
    if (m_logOpen) placeRight(m_btnCopy, x, bottom + pad);
    else ShowWindow(m_btnCopy, SW_HIDE);
    if (m_busy) { x -= 160; place(m_progress, x, bottom + BAR_H / 2 - 4, 160, 8); x -= MARGIN; }
    else ShowWindow(m_progress, SW_HIDE);
    place(m_status, MARGIN, bottom + pad, max(0, x - MARGIN), BTN_H);

    if (m_logOpen) bottom -= LOG_H;
    place(m_editLog, 0, bottom, w, LOG_H, m_logOpen);

    if (m_advanced) {
        bottom -= BAR_H;
        x = MARGIN;
        auto field = [&](HWND label, HWND ctl, int cw, bool isCombo) {
            const int lw = width(label, 6);
            place(label, x, bottom + pad - 3, lw, BTN_H);
            x += lw + GAP;
            // The height given to a combo box is that of its open list
            place(ctl, x, bottom + pad, cw, isCombo ? 260 : 25);
            x += cw + MARGIN;
        };
        field(m_lblType, m_comboType, 110, true);
        field(m_lblMP, m_editMP, 150, false);
        field(m_lblDistro, m_comboDistro, max(110, min(200, w - x - width(m_lblDistro, 6) - GAP - MARGIN)), true);
    } else {
        for (HWND c : { m_lblType, m_comboType, m_lblMP, m_editMP, m_lblDistro, m_comboDistro }) ShowWindow(c, SW_HIDE);
    }

    bottom -= BAR_H;
    x = MARGIN;
    for (HWND c : { m_chkRO, m_chkOpen }) {
        const int cw = width(c, 26);
        place(c, x, bottom + pad, cw, BTN_H);
        x += cw + MARGIN;
    }
    x = w - MARGIN;
    placeRight(m_btnAdvanced, x, bottom + pad);

    place(m_list, 0, BAR_H, w, max(0, bottom - BAR_H));
    InvalidateRect(m_hwnd, nullptr, TRUE);
    InvalidateRect(m_list, nullptr, TRUE);  // the row buttons are aligned to its right edge
}

// A new language needs new texts and a new theme needs the controls created under the
// new app mode: both are simplest to get right by building everything again.
void AppWindow::rebuildControls() {
    const bool readOnly = checked(m_chkRO);
    const LRESULT type = SendMessageW(m_comboType, CB_GETCURSEL, 0, 0);
    const std::wstring mp = ControlText(m_editMP), log = ControlText(m_editLog), status = ControlText(m_status);

    // Arabic mirrors the whole client area, the way the shell does on an arabic system
    LONG ex = GetWindowLongW(m_hwnd, GWL_EXSTYLE);
    ex = rtl() ? (ex | WS_EX_LAYOUTRTL) : (ex & ~WS_EX_LAYOUTRTL);
    SetWindowLongW(m_hwnd, GWL_EXSTYLE, ex);

    m_btnLog = nullptr;
    for (HWND child; (child = GetWindow(m_hwnd, GW_CHILD)) != nullptr;) DestroyWindow(child);
    createControls();
    applyTheme();

    SendMessageW(m_chkRO, BM_SETCHECK, readOnly ? BST_CHECKED : BST_UNCHECKED, 0);
    SendMessageW(m_comboType, CB_SETCURSEL, type, 0);
    SetWindowTextW(m_editMP, mp.c_str());
    SetWindowTextW(m_status, status.c_str());
    appendLog(log);
    fillDistros();
    rebuildRows();
}

void AppWindow::applyTheme() {
    Theme::initProcess();   // dark message boxes and combo drop-downs
    Theme::applyWindow(m_hwnd);
    EnumChildWindows(m_hwnd, [](HWND child, LPARAM) -> BOOL {
        Theme::applyControl(child, IsInputControl(child));
        return TRUE;
    }, 0);
    Theme::applyControl(m_editLog, false);  // the dark scroll bar comes with the Explorer theme
    // The themed progress bar ignores colors
    SetWindowTheme(m_progress, L"", L"");
    SetWindowLongW(m_progress, GWL_EXSTYLE, GetWindowLongW(m_progress, GWL_EXSTYLE) & ~WS_EX_STATICEDGE);
    SetWindowPos(m_progress, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    SendMessageW(m_progress, PBM_SETBARCOLOR, 0, Theme::palette().accent);
    SendMessageW(m_progress, PBM_SETBKCOLOR, 0, Theme::palette().button);
    RedrawWindow(m_hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
}

HBRUSH AppWindow::onCtlColor(HDC hdc, HWND ctl, UINT msg) {
    const auto& p = Theme::palette();
    SetTextColor(hdc, p.text);
    // A read-only edit asks for the static color
    if (msg == WM_CTLCOLOREDIT || msg == WM_CTLCOLORLISTBOX || ctl == m_editLog) {
        SetBkColor(hdc, p.surface);
        return Theme::surfaceBrush();
    }
    const bool band = ctl == m_lblDisks || ctl == m_status || ctl == m_btnRefresh || ctl == m_btnCompact ||
                      ctl == m_btnSettings || ctl == m_btnLog || ctl == m_btnCopy;
    SetBkColor(hdc, band ? p.toolbar : p.window);
    return band ? Theme::toolbarBrush() : Theme::windowBrush();
}

// ── Drawing ──────────────────────────────────────────────

static void FillRound(HDC dc, const RECT& rc, COLORREF fill, COLORREF line) {
    HBRUSH br = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, line);
    HGDIOBJ oldBr = SelectObject(dc, br), oldPen = SelectObject(dc, pen);
    RoundRect(dc, rc.left, rc.top, rc.right, rc.bottom, 8, 8);
    SelectObject(dc, oldPen);
    SelectObject(dc, oldBr);
    DeleteObject(pen);
    DeleteObject(br);
}

static void Text(HDC dc, HFONT font, COLORREF color, const std::wstring& s, RECT rc, UINT align = DT_LEFT) {
    HGDIOBJ old = SelectObject(dc, font);
    SetTextColor(dc, color);
    SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, s.c_str(), -1, &rc, align | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, old);
}

void AppWindow::drawButton(DRAWITEMSTRUCT* dis) {
    const auto& p = Theme::palette();
    FillRound(dis->hDC, dis->rcItem, (dis->itemState & ODS_SELECTED) ? p.button_down : p.button, p.border);
    Text(dis->hDC, m_font, (dis->itemState & ODS_DISABLED) ? p.hint : p.text, ControlText(dis->hwndItem), dis->rcItem, DT_CENTER);
    if ((dis->itemState & ODS_FOCUS) && !(dis->itemState & ODS_NOFOCUSRECT)) {
        RECT fr = dis->rcItem;
        InflateRect(&fr, -3, -3);
        DrawFocusRect(dis->hDC, &fr);
    }
}

// The buttons of a row, the main one first. Drawing and clicking both go through here.
std::vector<AppWindow::RowButton> AppWindow::rowButtons(const Row& r, const RECT& rc) {
    std::vector<RowButton> buttons;
    if (r.kind == Row::Disk) {
        if (r.disk >= 0 && m_disks[r.disk].busType == L"USB") buttons.push_back({{}, CMD_EJECT, tr(S_EJECT)});
    } else if (r.kind == Row::Volume) {
        if (r.mountPoint.empty()) buttons.push_back({{}, CMD_CONNECT, tr(S_CONNECT)});
        else buttons = { {{}, CMD_OPEN, tr(S_OPEN)}, {{}, CMD_DISCONNECT, tr(S_DISCONNECT)} };
    }
    int right = rc.right - Theme::MARGIN;
    const int top = (rc.top + rc.bottom - Theme::BTN_H) / 2;
    for (auto b = buttons.rbegin(); b != buttons.rend(); ++b) {
        const int w = Theme::textWidth(m_font, b->text) + 28;
        b->rc = { right - w, top, right, top + Theme::BTN_H };
        right -= w + Theme::GAP;
    }
    return buttons;
}

void AppWindow::drawRow(DRAWITEMSTRUCT* dis) {
    if (dis->itemID >= m_rows.size()) return;
    const Row& r = m_rows[dis->itemID];
    const auto& p = Theme::palette();
    HDC dc = dis->hDC;
    RECT rc = dis->rcItem;
    const bool focused = (dis->itemState & ODS_FOCUS) && !(dis->itemState & ODS_NOFOCUSRECT);

    FillRect(dc, &rc, r.kind == Row::Disk ? Theme::toolbarBrush() : Theme::surfaceBrush());
    HBRUSH line = CreateSolidBrush(p.border);
    RECT edge = { rc.left, rc.bottom - 1, rc.right, rc.bottom };
    FillRect(dc, &edge, line);
    DeleteObject(line);

    int right = rc.right - Theme::MARGIN;
    const bool wait = m_busy || !m_scanned;
    for (auto& b : rowButtons(r, rc)) {
        const bool main = b.cmd == CMD_CONNECT && !wait;
        FillRound(dc, b.rc, main ? p.accent : p.button, main ? p.accent : p.border);
        Text(dc, m_font, wait && b.cmd != CMD_OPEN ? p.hint : main ? p.on_accent : p.text, b.text, b.rc, DT_CENTER);
        right = min(right, b.rc.left - Theme::MARGIN);
    }

    if (r.kind == Row::Note) {
        rc.left += Theme::MARGIN + (r.disk >= 0 ? 20 : 0);
        Text(dc, m_fontSmall, p.hint, r.title, rc);
    } else {
        const bool volume = r.kind == Row::Volume, connected = !r.mountPoint.empty();
        int x = rc.left + Theme::MARGIN + (volume ? 20 : 0);
        const bool locked = r.badge.rfind(L"luks", 0) == 0 && !connected;
        const wchar_t* icon = !volume ? L"\uEDA2" : locked ? L"\uE72E" : L"\uE8B7";  // drive, lock, folder
        Text(dc, m_fontIcon, connected ? p.success : p.text, icon, { x, rc.top, x + 28, rc.bottom });
        x += 36;
        if (!r.badge.empty()) {
            const int w = Theme::textWidth(m_fontSmall, r.badge.c_str()) + 16, mid = (rc.top + rc.bottom) / 2;
            const RECT badge = { right - w, mid - 11, right, mid + 11 };
            FillRound(dc, badge, p.window, p.border);
            Text(dc, m_fontSmall, p.hint, r.badge, badge, DT_CENTER);
            right -= w + Theme::MARGIN;
        }
        const int mid = r.detail.empty() ? rc.bottom : (rc.top + rc.bottom) / 2 + 1;
        Text(dc, volume ? m_font : m_fontBold, p.text, r.title, { x, rc.top + (r.detail.empty() ? 0 : 5), right, mid });
        Text(dc, m_fontSmall, connected ? p.success : p.hint, r.detail, { x, mid, right, rc.bottom - 6 });
    }
    if (focused) {
        InflateRect(&rc, -2, -2);
        if (r.kind == Row::Note) rc.left = dis->rcItem.left + 2;
        SetTextColor(dc, p.text);
        DrawFocusRect(dc, &rc);
    }
}

// ── The list ─────────────────────────────────────────────

void AppWindow::rebuildRows() {
    const auto mounted = m_ops.mounted();
    std::vector<bool> shown(mounted.size());
    m_rows.clear();

    auto connectedRow = [&](size_t i, const std::wstring& title, int disk, int part) {
        const auto& v = mounted[i];
        shown[i] = true;
        m_rows.push_back({Row::Volume, title, trf(v.readOnly ? S_DETAIL_MOUNTED_RO : S_DETAIL_MOUNTED, v.mountPoint.c_str()),
                          v.type, disk, part, v.distro, v.mountPoint});
    };
    bool systemHidden = false;
    for (int d = 0; d < (int)m_disks.size(); d++) {
        const DiskInfo& disk = m_disks[d];
        if (disk.isSystem || disk.isBoot) { systemHidden = true; continue; }
        m_rows.push_back({Row::Disk, disk.model, disk.busType + L", " + FormatSize(disk.sizeBytes), L"", d});

        auto addVolume = [&](int part, uint64_t offset, std::wstring title, const std::wstring& label, const std::wstring& fs, const std::wstring& letter) {
            if (!label.empty()) title = label + L"  ·  " + title;
            bool connected = false;
            for (size_t i = 0; i < mounted.size(); i++)
                if (!shown[i] && mounted[i].diskNumber == disk.number && mounted[i].partOffset == offset) {
                    connectedRow(i, title, d, part);
                    connected = true;
                }
            if (connected) return;
            const std::wstring detail = fs == L"luks" ? tr(S_DETAIL_LUKS)
                                      : !letter.empty() ? trf(S_DETAIL_LETTER, letter.c_str()) : L"";
            m_rows.push_back({Row::Volume, title, detail, fs, d, part});
        };
        int service = 0;
        for (int i = 0; i < (int)disk.partitions.size(); i++) {
            const auto& p = disk.partitions[i];
            if (p.isService() && !m_expanded.count(disk.number)) { service++; continue; }
            addVolume(i, p.offset, trf(S_VOLUME_PART, p.number, FormatSize(p.sizeBytes).c_str()), p.label, p.fs, p.letter);
        }
        if (disk.partitions.empty()) addVolume(-1, 0, trf(S_VOLUME_DISK, FormatSize(disk.sizeBytes).c_str()), disk.label, disk.fs, L"");
        if (service) {
            Row note{Row::Note, L"▸  " + trf(S_NOTE_HIDDEN, service), L"", L"", d};
            note.action = CMD_TOGGLE_HIDDEN;
            m_rows.push_back(note);
        }
    }
    // Volumes whose disk is not recognised: connected by an earlier run, or unplugged
    bool header = false;
    for (size_t i = 0; i < mounted.size(); i++) {
        if (shown[i]) continue;
        if (!header) m_rows.push_back({Row::Disk, tr(S_GROUP_OTHER)});
        header = true;
        connectedRow(i, mounted[i].distro + L": " + mounted[i].mountPoint, -1, -1);
    }
    if (m_rows.empty()) m_rows.push_back({Row::Note, tr(m_scanFailed ? S_STATUS_SCAN_FAILED : m_scanned || !m_disks.empty() ? S_NOTE_EMPTY : S_STATUS_REFRESHING)});
    if (systemHidden) m_rows.push_back({Row::Note, tr(S_NOTE_SYSTEM)});

    const LRESULT sel = SendMessageW(m_list, LB_GETCURSEL, 0, 0), top = SendMessageW(m_list, LB_GETTOPINDEX, 0, 0);
    SendMessageW(m_list, WM_SETREDRAW, FALSE, 0);
    SendMessageW(m_list, LB_RESETCONTENT, 0, 0);
    for (auto& r : m_rows) {  // the text is what a screen reader reads out
        std::wstring s = r.title;
        for (auto* part : { &r.badge, &r.detail }) if (!part->empty()) s += L", " + *part;
        SendMessageW(m_list, LB_ADDSTRING, 0, (LPARAM)s.c_str());
    }
    SendMessageW(m_list, LB_SETCURSEL, sel, 0);
    SendMessageW(m_list, LB_SETTOPINDEX, top, 0);
    SendMessageW(m_list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(m_list, nullptr, TRUE);
}

LRESULT CALLBACK AppWindow::ListProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR ref) {
    auto* self = (AppWindow*)ref;
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, ListProc, 0);
    if (msg == WM_GETDLGCODE && lp && ((MSG*)lp)->wParam == VK_RETURN) return DLGC_WANTMESSAGE;
    const LRESULT result = DefSubclassProc(h, msg, wp, lp);
    if (msg == WM_LBUTTONUP) {
        const POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
        const DWORD hit = (DWORD)SendMessageW(h, LB_ITEMFROMPOINT, 0, MAKELPARAM(pt.x, pt.y));
        const int idx = LOWORD(hit);
        if (HIWORD(hit) || idx >= (int)self->m_rows.size()) return result;
        RECT rc;
        SendMessageW(h, LB_GETITEMRECT, idx, (LPARAM)&rc);
        const Row& r = self->m_rows[idx];
        UINT cmd = PtInRect(&rc, pt) ? r.action : 0;
        for (auto& b : self->rowButtons(r, rc)) if (PtInRect(&b.rc, pt)) cmd = b.cmd;
        if (cmd) self->rowAction(idx, cmd);
    } else if (msg == WM_KEYDOWN) {
        if (wp == VK_F5) { self->scan(); return result; }
        const int idx = (int)SendMessageW(h, LB_GETCURSEL, 0, 0);
        if (idx < 0 || idx >= (int)self->m_rows.size()) return result;
        const auto buttons = self->rowButtons(self->m_rows[idx], RECT{});
        UINT cmd = 0;
        // Enter presses the first button of the row, Delete the last one
        if (wp == VK_RETURN) cmd = buttons.empty() ? self->m_rows[idx].action : buttons.front().cmd;
        if (wp == VK_DELETE && !buttons.empty() && buttons.back().cmd != CMD_CONNECT) cmd = buttons.back().cmd;
        if (cmd) self->rowAction(idx, cmd);
    }
    return result;
}

void AppWindow::rowAction(int idx, UINT cmd) {
    const Row r = m_rows[idx];  // a copy: the list is rebuilt behind it
    if (cmd == CMD_TOGGLE_HIDDEN) {
        m_expanded.insert(m_disks[r.disk].number);
        rebuildRows();
        return;
    }
    if (cmd == CMD_OPEN) { m_ops.openInExplorer(r.distro, r.mountPoint); return; }
    if (m_busy || !m_scanned) return;  // not before it is known what is connected already
    if (cmd == CMD_CONNECT) connectRow(r);
    if (cmd == CMD_DISCONNECT)
        runOp(tr(S_STATUS_DISCONNECTING), [this, r](std::wstring& msg) { return m_ops.disconnect(r.distro, r.mountPoint, msg); });
    if (cmd == CMD_EJECT) {
        const DiskInfo disk = m_disks[r.disk];
        runOp(tr(S_STATUS_DISCONNECTING), [this, disk](std::wstring& msg) { return m_ops.eject(disk, msg); });
    }
}

// ── Commands ─────────────────────────────────────────────

void AppWindow::onCommand(WORD id, WORD code) {
    switch (id) {
    case IDOK:  // Enter; an owner-drawn button does not take it by itself
        if ((GetWindowLongW(GetFocus(), GWL_STYLE) & BS_TYPEMASK) == BS_OWNERDRAW && GetFocus() != m_list)
            SendMessageW(GetFocus(), BM_CLICK, 0, 0);
        break;
    case IDC_BTN_REFRESH:  scan(); break;
    case IDC_BTN_COMPACT:  compact(); break;
    case IDC_BTN_SETTINGS: showSettings(); break;
    case IDC_BTN_ADVANCED: m_advanced = !m_advanced; layout(); break;
    case IDC_BTN_LOG:      m_logOpen = !m_logOpen; layout(); break;
    case IDC_BTN_COPY_LOG: copyLog(); break;
    case IDC_CHECK_OPEN:   Prefs::write(L"OpenAfter", checked(m_chkOpen) ? L"1" : L"0"); break;
    case IDC_COMBO_DISTRO:
        if (code == CBN_SELCHANGE) Prefs::write(L"Distro", ControlText(m_comboDistro));
        break;
    }
}

// The one picked last time, else the default one
void AppWindow::fillDistros() {
    const std::wstring saved = Prefs::read(L"Distro", L"");
    int sel = 0;
    bool haveSaved = false;
    SendMessageW(m_comboDistro, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < (int)m_distros.size(); i++) {
        SendMessageW(m_comboDistro, CB_ADDSTRING, 0, (LPARAM)m_distros[i].first.c_str());
        if (m_distros[i].first == saved) { sel = i; haveSaved = true; }
        else if (m_distros[i].second && !haveSaved) sel = i;
    }
    SendMessageW(m_comboDistro, CB_SETCURSEL, sel, 0);
}

void AppWindow::scan() {
    if (m_scanning || m_busy) { m_scanAgain = true; return; }
    m_scanAgain = false;
    m_scanning = true;
    m_threads++;
    std::thread([this]() {
        // Disks first: they are what the user is waiting for
        std::vector<DiskInfo> disks;
        const bool ok = m_ops.getPhysicalDisks(disks);
        PostMessageW(m_hwnd, WM_APP_DISKS_LOADED, 0, (LPARAM)(ok ? new std::vector<DiskInfo>(disks) : nullptr));
        auto* distros = new std::vector<std::pair<std::wstring, bool>>(m_ops.bridge.getDistros());
        const bool any = !distros->empty();
        PostMessageW(m_hwnd, WM_APP_DISTROS_LOADED, 0, (LPARAM)distros);
        const int restored = any ? m_ops.syncMounts(disks) : 0;
        if (ok) PostMessageW(m_hwnd, WM_APP_DISKS_LOADED, 0, (LPARAM)new std::vector<DiskInfo>(std::move(disks)));
        PostMessageW(m_hwnd, WM_APP_SCAN_DONE, restored, 0);
        m_threads--;
    }).detach();
}

// Windows sees nothing inside a disk that is attached to WSL: until syncMounts() has
// looked there, keep what was known before
void AppWindow::onDisksLoaded(std::vector<DiskInfo> disks) {
    for (auto& d : disks)
        for (auto& old : m_disks) {
            if (old.number != d.number || old.sizeBytes != d.sizeBytes || old.model != d.model) continue;
            if (d.partitions.empty() && d.fs.empty()) { d.partitions = old.partitions; d.fs = old.fs; d.label = old.label; }
            for (auto& p : d.partitions)
                for (auto& o : old.partitions)
                    if (p.offset == o.offset && p.fs.empty()) { p.fs = o.fs; p.label = o.label; }
        }
    m_disks = std::move(disks);
    rebuildRows();
}

void AppWindow::setBusy(bool on) {
    m_busy = on;
    // Compaction stops WSL: not before it is known what an earlier run left connected
    EnableWindow(m_btnCompact, !on && m_scanned);
    const LONG_PTR style = GetWindowLongPtrW(m_progress, GWL_STYLE);
    SetWindowLongPtrW(m_progress, GWL_STYLE, on ? style | PBS_MARQUEE : style & ~PBS_MARQUEE);
    SendMessageW(m_progress, PBM_SETMARQUEE, on, 0);
    SendMessageW(m_progress, PBM_SETPOS, 0, 0);
    layout();
}

void AppWindow::runOp(const std::wstring& status, std::function<bool(std::wstring&)> op) {
    setBusy(true);
    setStatus(status);
    m_threads++;
    std::thread([this, op]() {
        auto* msg = new std::wstring;
        const bool ok = op(*msg);
        PostMessageW(m_hwnd, WM_APP_OP_DONE, ok, (LPARAM)msg);
        m_threads--;
    }).detach();
}

void AppWindow::connectRow(const Row& r) {
    const DiskInfo disk = m_disks[r.disk];
    const PartitionInfo part = r.part >= 0 ? disk.partitions[r.part] : PartitionInfo{};
    MountOptions o;
    o.distro = ControlText(m_comboDistro);
    if (o.distro.empty()) {
        MessageBoxW(m_hwnd, tr(S_WSL_MISSING_BODY), tr(S_T_WSL_MISSING), MB_ICONERROR);
        return;
    }
    o.readOnly = checked(m_chkRO);
    const LRESULT type = SendMessageW(m_comboType, CB_GETCURSEL, 0, 0);
    o.type = type > 0 ? kTypes[type] : L"";

    const std::wstring typed = ControlText(m_editMP);
    o.mountPoint = cleanMountPoint(typed);
    if (typed.empty()) {
        o.mountPoint = L"/mnt/disk" + std::to_wstring(disk.number);
        if (part.number) o.mountPoint += L"p" + std::to_wstring(part.number);
    } else if (o.mountPoint.empty()) {
        MessageBoxW(m_hwnd, tr(S_BAD_MOUNT_POINT), tr(S_T_ERROR), MB_ICONERROR);
        return;
    }
    SetWindowTextW(m_editMP, L"");  // it was meant for this volume only
    SendMessageW(m_comboType, CB_SETCURSEL, 0, 0);

    const bool open = checked(m_chkOpen);
    runOp(tr(S_STATUS_CONNECTING), [=](std::wstring& msg) {
        const bool ok = m_ops.connect(disk, part, o, msg);
        if (ok && open)
            PostMessageW(m_hwnd, WM_APP_OPEN_VOLUME, 0, (LPARAM)new std::pair<std::wstring, std::wstring>(o.distro, o.mountPoint));
        return ok;
    });
}

void AppWindow::onClose() {
    if (m_busy) {
        if (!m_closeWhenIdle && MessageBoxW(m_hwnd, tr(S_CLOSE_OP_RUNNING), tr(S_T_OP_RUNNING), MB_YESNO | MB_ICONQUESTION) == IDYES) {
            if (m_busy) { m_closeWhenIdle = true; return; }
        } else return;
    }
    m_closeWhenIdle = false;
    if (!m_ops.mounted().empty()) {
        const int answer = MessageBoxW(m_hwnd, tr(S_CLOSE_HAS_MOUNTS), tr(S_CLOSE), MB_YESNOCANCEL | MB_ICONQUESTION);
        if (answer == IDCANCEL) return;
        if (answer == IDYES) {
            m_closeWhenIdle = true;
            runOp(tr(S_STATUS_DISCONNECTING), [this](std::wstring& msg) { return m_ops.disconnectAll(msg); });
            return;
        }
    }
    // A scan may still be running and it uses this window: let it finish out of sight
    ShowWindow(m_hwnd, SW_HIDE);
    while (m_threads > 0) {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);
        Sleep(20);
    }
    DestroyWindow(m_hwnd); // stop painting before the fonts go away
    for (HFONT f : { m_font, m_fontBold, m_fontSmall, m_fontIcon }) DeleteObject(f);
}

// ── Status and log ───────────────────────────────────────

void AppWindow::setStatus(const std::wstring& text) {
    std::wstring line = text;
    for (auto& c : line) if (c == L'\n' || c == L'\r') c = L' ';
    SetWindowTextW(m_status, line.c_str());
    appendLog(L"STATUS: " + line + L"\r\n");
}

void AppWindow::appendLog(const std::wstring& text) {
    // An edit control wants \r\n, the scripts and their output come with \n
    std::wstring s;
    for (size_t i = 0; i < text.size(); i++) {
        if (text[i] == L'\n' && (i == 0 || text[i - 1] != L'\r')) s += L'\r';
        s += text[i];
    }
    const int len = GetWindowTextLengthW(m_editLog);
    SendMessageW(m_editLog, EM_SETSEL, (WPARAM)len, (LPARAM)len);
    SendMessageW(m_editLog, EM_REPLACESEL, 0, (LPARAM)s.c_str());
    SendMessageW(m_editLog, WM_VSCROLL, SB_BOTTOM, 0);
}

void AppWindow::copyLog() {
    const std::wstring text = ControlText(m_editLog);
    if (!OpenClipboard(m_hwnd)) return;
    EmptyClipboard();
    const size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (void* dst = hg ? GlobalLock(hg) : nullptr) {
        memcpy(dst, text.c_str(), bytes);
        GlobalUnlock(hg);
        SetClipboardData(CF_UNICODETEXT, hg);
    } else if (hg) {
        GlobalFree(hg);
    }
    CloseClipboard();
}

// ── Compaction ───────────────────────────────────────────

struct CompactDlgParam {
    std::vector<WSLImage> images;
    int selected = -1;
};

INT_PTR CALLBACK AppWindow::CompactDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp) {
    auto* p = (CompactDlgParam*)GetWindowLongPtrW(hDlg, DWLP_USER);
    switch (msg) {
    case WM_INITDIALOG: {
        SetWindowLongPtrW(hDlg, DWLP_USER, (LONG_PTR)lp);
        p = (CompactDlgParam*)lp;
        SetWindowTextW(hDlg, tr(S_COMPACT_VHDX));
        SetDlgItemTextW(hDlg, IDC_STATIC_COMPACT_INFO, tr(S_COMPACT_PICK));
        SetDlgItemTextW(hDlg, IDOK, tr(S_COMPACT_OK));
        SetDlgItemTextW(hDlg, IDCANCEL, tr(S_CANCEL));
        ThemeDialog(hDlg);
        HWND lb = GetDlgItem(hDlg, IDC_LIST_IMAGES);
        for (auto& img : p->images) {
            std::wstring s = FormatSize(img.sizeBytes) + L" — " + img.name + L"  (" + img.vhdxPath + L")";
            SendMessageW(lb, LB_ADDSTRING, 0, (LPARAM)s.c_str());
        }
        SendMessageW(lb, LB_SETCURSEL, 0, 0);
        return TRUE;
    }
    case WM_COMMAND: {
        WORD id = LOWORD(wp);
        if (id == IDOK || (id == IDC_LIST_IMAGES && HIWORD(wp) == LBN_DBLCLK)) {
            p->selected = (int)SendMessageW(GetDlgItem(hDlg, IDC_LIST_IMAGES), LB_GETCURSEL, 0, 0);
            if (p->selected >= 0) EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (id == IDCANCEL) { EndDialog(hDlg, IDCANCEL); return TRUE; }
        break;
    }
    case WM_CTLCOLORDLG: case WM_CTLCOLORSTATIC: case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX:
        return (INT_PTR)Theme::dlgCtlColor((HDC)wp, msg);
    }
    return FALSE;
}

void AppWindow::compact() {
    if (m_busy || !m_scanned) return;
    if (!m_ops.mounted().empty()) {
        MessageBoxW(m_hwnd, tr(S_COMPACT_NEED_UNMOUNT), tr(S_COMPACT_VHDX), MB_ICONWARNING);
        return;
    }
    CompactDlgParam param{ m_ops.getWSLImages() };
    if (param.images.empty()) {
        MessageBoxW(m_hwnd, tr(S_COMPACT_NO_IMAGES), tr(S_COMPACT_VHDX), MB_ICONWARNING);
        return;
    }
    if (DialogBoxParamW(m_hInst, MAKEINTRESOURCEW(IDD_DIALOG_COMPACT), m_hwnd, CompactDlgProc, (LPARAM)&param) != IDOK)
        return;
    const WSLImage img = param.images[param.selected];
    const HWND hwnd = m_hwnd;
    runOp(trf(S_STATUS_COMPACTING, img.name.c_str(), FormatSize(img.sizeBytes).c_str()), [this, img, hwnd](std::wstring& msg) {
        m_ops.bridge.setProgressCallback([hwnd](int p) { PostMessageW(hwnd, WM_APP_PROGRESS, (WPARAM)p, 0); });
        const bool ok = m_ops.compact(img, msg);
        m_ops.bridge.setProgressCallback(nullptr);
        return ok;
    });
}

// Dark title bar plus the dark control themes for a modal dialog and its children.
static void ThemeDialog(HWND hDlg) {
    Theme::applyWindow(hDlg);
    EnumChildWindows(hDlg, [](HWND child, LPARAM) -> BOOL {
        Theme::applyControl(child, IsInputControl(child));
        return TRUE;
    }, 0);
}

// ── Settings ─────────────────────────────────────────────

// Both pickers apply at once and are saved right away: there is nothing to confirm,
// and the window behind repaints itself so the choice is visible immediately.
INT_PTR CALLBACK AppWindow::SettingsDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_INITDIALOG: {
        SetWindowLongPtrW(hDlg, DWLP_USER, (LONG_PTR)lp);  // owner window
        HWND lang = GetDlgItem(hDlg, IDC_COMBO_LANGUAGE);
        HWND theme = GetDlgItem(hDlg, IDC_COMBO_THEME);
        for (int i = 0; languageCode(i); i++) {
            SendMessageW(lang, CB_ADDSTRING, 0, (LPARAM)languageName((size_t)i));
            if (language() == languageCode(i)) SendMessageW(lang, CB_SETCURSEL, i, 0);
        }
        for (int i = 0; Theme::modes()[i]; i++) {
            SendMessageW(theme, CB_ADDSTRING, 0, (LPARAM)Theme::modeName((size_t)i));
            if (Theme::mode() == Theme::modes()[i]) SendMessageW(theme, CB_SETCURSEL, i, 0);
        }
        HWND about = GetDlgItem(hDlg, IDC_LINK_ABOUT);
        SetWindowTextW(about, L"WSL Partition Manager " APP_VERSION L"\n\u00A9 2026 " APP_AUTHOR L", MIT\n<a>" APP_URL L"</a>");
        LITEM link{};  // the default link blue is hard to read on a dark window
        link.mask = LIF_ITEMINDEX | LIF_STATE;
        link.state = link.stateMask = LIS_DEFAULTCOLORS;
        SendMessageW(about, LM_SETITEM, 0, (LPARAM)&link);
        SendMessageW(hDlg, WM_APP_RETRANSLATE, 0, 0);
        return TRUE;
    }
    case WM_NOTIFY: {
        const auto* n = (NMHDR*)lp;
        if (n->idFrom == IDC_LINK_ABOUT && (n->code == NM_CLICK || n->code == NM_RETURN)) {
            // Through Explorer, or the browser would start with administrator rights
            wchar_t explorer[MAX_PATH];
            GetWindowsDirectoryW(explorer, MAX_PATH - 20);
            wcscat_s(explorer, L"\\explorer.exe");
            ShellExecuteW(nullptr, L"open", explorer, L"" APP_URL, nullptr, SW_SHOWNORMAL);
        }
        break;
    }
    case WM_APP_RETRANSLATE:
        SetWindowTextW(hDlg, tr(S_SETTINGS_TITLE));
        SetDlgItemTextW(hDlg, IDC_LBL_LANGUAGE, tr(S_LANGUAGE));
        SetDlgItemTextW(hDlg, IDC_LBL_THEME, tr(S_THEME));
        SetDlgItemTextW(hDlg, IDC_LBL_ABOUT, tr(S_ABOUT));
        SetDlgItemTextW(hDlg, IDOK, tr(S_CLOSE));
        ThemeDialog(hDlg);
        RedrawWindow(hDlg, nullptr, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
        return TRUE;
    case WM_COMMAND: {
        const WORD id = LOWORD(wp);
        if ((id == IDC_COMBO_LANGUAGE || id == IDC_COMBO_THEME) && HIWORD(wp) == CBN_SELCHANGE) {
            const int sel = (int)SendMessageW((HWND)lp, CB_GETCURSEL, 0, 0);
            if (sel < 0) return TRUE;
            if (id == IDC_COMBO_LANGUAGE) {
                setLanguage(languageCode(sel));
                // The picker itself lists the languages in their own names, so only
                // the labels around it need redoing.
                SendMessageW(hDlg, WM_APP_RETRANSLATE, 0, 0);
                HWND theme = GetDlgItem(hDlg, IDC_COMBO_THEME);
                const int cur = (int)SendMessageW(theme, CB_GETCURSEL, 0, 0);
                SendMessageW(theme, CB_RESETCONTENT, 0, 0);
                for (int i = 0; Theme::modes()[i]; i++)
                    SendMessageW(theme, CB_ADDSTRING, 0, (LPARAM)Theme::modeName((size_t)i));
                SendMessageW(theme, CB_SETCURSEL, cur, 0);
            } else {
                Theme::setMode(Theme::modes()[sel]);
                SendMessageW(hDlg, WM_APP_RETRANSLATE, 0, 0);
            }
            Prefs::save();
            PostMessageW((HWND)GetWindowLongPtrW(hDlg, DWLP_USER), WM_APP_PREFS_CHANGED, 0, 0);
            return TRUE;
        }
        if (id == IDOK || id == IDCANCEL) { EndDialog(hDlg, IDOK); return TRUE; }
        break;
    }
    case WM_CTLCOLORDLG: case WM_CTLCOLORSTATIC: case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX:
        return (INT_PTR)Theme::dlgCtlColor((HDC)wp, msg);
    }
    return FALSE;
}

void AppWindow::showSettings() {
    DialogBoxParamW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(IDD_DIALOG_SETTINGS),
                    m_hwnd, SettingsDlgProc, (LPARAM)m_hwnd);
}

// ── LUKS key ─────────────────────────────────────────────

// The bytes of a key file picked by the user; cryptsetup takes at most 8 MB
static bool ReadKeyFile(HWND owner, std::string& key) {
    wchar_t path[MAX_PATH] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFile = path;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR | OFN_DONTADDTORECENT;
    if (!GetOpenFileNameW(&ofn)) return false;
    HANDLE h = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    LARGE_INTEGER size{};
    DWORD got = 0;
    if (h != INVALID_HANDLE_VALUE && GetFileSizeEx(h, &size) && size.QuadPart > 0 && size.QuadPart <= 8 * 1024 * 1024) {
        key.resize((size_t)size.QuadPart);
        if (!ReadFile(h, key.data(), (DWORD)key.size(), &got, nullptr)) got = 0;
    }
    if (h != INVALID_HANDLE_VALUE) CloseHandle(h);
    if (got == 0 || got != key.size()) {
        MessageBoxW(owner, tr(S_KEYFILE_FAILED), tr(S_T_ERROR), MB_ICONERROR);
        return false;
    }
    return true;
}

INT_PTR CALLBACK AppWindow::PasswordDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp) {
    auto* req = (KeyRequest*)GetWindowLongPtrW(hDlg, DWLP_USER);
    switch (msg) {
    case WM_INITDIALOG:
        SetWindowLongPtrW(hDlg, DWLP_USER, (LONG_PTR)lp);
        SetWindowTextW(hDlg, tr(S_T_LUKS));
        SetDlgItemTextW(hDlg, IDC_STATIC_TEXT, tr(((KeyRequest*)lp)->retry ? S_LUKS_RETRY : S_LUKS_PROMPT));
        SetDlgItemTextW(hDlg, IDC_CHECK_SHOW, tr(S_LUKS_SHOW));
        SetDlgItemTextW(hDlg, IDC_BTN_KEYFILE, tr(S_LUKS_KEYFILE));
        SetDlgItemTextW(hDlg, IDOK, tr(S_BTN_OK));
        SetDlgItemTextW(hDlg, IDCANCEL, tr(S_CANCEL));
        SendDlgItemMessageW(hDlg, IDC_EDIT_PWD_INPUT, EM_SETLIMITTEXT, 512, 0);  // the limit of cryptsetup
        ThemeDialog(hDlg);
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wp) == IDC_CHECK_SHOW) {
            HWND edit = GetDlgItem(hDlg, IDC_EDIT_PWD_INPUT);
            SendMessageW(edit, EM_SETPASSWORDCHAR, IsDlgButtonChecked(hDlg, IDC_CHECK_SHOW) ? 0 : L'\u25CF', 0);
            InvalidateRect(edit, nullptr, TRUE);
            SetFocus(edit);
            return TRUE;
        }
        if (LOWORD(wp) == IDC_BTN_KEYFILE) {
            if (ReadKeyFile(hDlg, req->key)) EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDOK) {
            wchar_t buf[513];
            const UINT n = GetDlgItemTextW(hDlg, IDC_EDIT_PWD_INPUT, buf, 513);
            if (n == 0) return TRUE;
            std::wstring typed(buf, n);
            req->key = WSLBridge::WideToUTF8(typed);
            SecureZeroMemory(typed.data(), typed.size() * sizeof(wchar_t));
            SecureZeroMemory(buf, sizeof(buf));
            SetDlgItemTextW(hDlg, IDC_EDIT_PWD_INPUT, L"");
            EndDialog(hDlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    case WM_CTLCOLORDLG: case WM_CTLCOLORSTATIC: case WM_CTLCOLORBTN:
    case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX:
        return (INT_PTR)Theme::dlgCtlColor((HDC)wp, msg);
    }
    return FALSE;
}
