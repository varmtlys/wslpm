#pragma once
#include "operations.h"
#include "theme.h"
#include "i18n.h"
#include "resource.h"
#include <windows.h>
#include <atomic>
#include <set>

class AppWindow {
public:
    static constexpr const wchar_t* CLASS_NAME = L"wslpmWindow";
    static bool Register(HINSTANCE hInst);
    bool Create(HINSTANCE hInst);
    HWND hwnd() const { return m_hwnd; }

private:
    // One line of the main list
    struct Row {
        enum Kind { Disk, Volume, Note } kind = Note;
        std::wstring title, detail, badge;
        int disk = -1;              // index in m_disks
        int part = -1;              // index in its partitions, -1: the entire disk
        std::wstring distro, mountPoint;  // set for a connected volume
        UINT action = 0;            // what a click on a note does
        const wchar_t* icon = nullptr;    // instead of the one that goes with the kind
    };
    struct RowButton { RECT rc; UINT cmd; const wchar_t* text; };

    // The first three are questions with a list of answers
    enum WizardStep { WizDisk, WizVolume, WizAccess, WizWork, WizDone, WizEnd, WizFailed };
    struct Wizard {
        HWND hwnd = nullptr;        // set while the wizard is open
        WizardStep step = WizDisk;
        std::vector<Row> rows;      // the answers of this step
        std::wstring picked[3];     // rowKey() of the one chosen in each step
        DiskInfo disk;
        PartitionInfo part;
        std::wstring distro, mountPoint;
        bool connecting = true;     // what WizWork does, or what has failed
        std::wstring result;        // what the operation had to say
    };

    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
    static LRESULT CALLBACK ListProc(HWND, UINT, WPARAM, LPARAM, UINT_PTR, DWORD_PTR);
    static INT_PTR CALLBACK PasswordDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
    static INT_PTR CALLBACK CompactDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
    static INT_PTR CALLBACK SettingsDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
    static INT_PTR CALLBACK WizardDlgProc(HWND hDlg, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT handleMsg(UINT msg, WPARAM wp, LPARAM lp);

    void onCreate();
    void onCommand(WORD id, WORD code);
    void onClose();
    HBRUSH onCtlColor(HDC hdc, HWND ctl, UINT msg);

    // Layout: created once per language or theme, placed on every resize
    void createControls();
    void rebuildControls();
    void layout();
    void applyTheme();

    // The list
    void rebuildRows();
    void drawButton(DRAWITEMSTRUCT* dis);
    void drawRow(DRAWITEMSTRUCT* dis);
    void drawRowText(HDC dc, const Row& r, const RECT& rc, int right);
    std::vector<RowButton> rowButtons(const Row& r, const RECT& rc);
    void rowAction(int idx, UINT cmd);

    // Background work
    void scan();
    void onDisksLoaded(std::vector<DiskInfo> disks);
    void runOp(const std::wstring& status, std::function<bool(std::wstring&)> op);
    void setBusy(bool on);
    void connectRow(const Row& r);
    void connect(const DiskInfo& disk, const PartitionInfo& part, const MountOptions& o, bool open);
    void compact();

    // The wizard
    void showWizard();
    void wizardInit(HWND hDlg);
    void themeWizard();
    void wizardUpdate();
    void wizardGo(WizardStep step);
    void wizardNext();
    void wizardBack();
    void drawWizardRow(DRAWITEMSTRUCT* dis);
    std::wstring rowKey(const Row& r) const;
    HWND front() const { return m_wiz.hwnd ? m_wiz.hwnd : m_hwnd; }  // what a question belongs to

    void showSettings();
    void fillDistros();
    void setStatus(const std::wstring& text);
    void appendLog(const std::wstring& text);
    void copyLog();
    bool checked(HWND box) const { return SendMessageW(box, BM_GETCHECK, 0, 0) == BST_CHECKED; }

    HWND m_hwnd = nullptr;
    HINSTANCE m_hInst = nullptr;

    HWND m_lblDisks = nullptr, m_btnWizard = nullptr, m_btnRefresh = nullptr, m_btnCompact = nullptr, m_btnSettings = nullptr,
         m_btnAbout = nullptr, m_tip = nullptr;
    HWND m_list = nullptr;
    HWND m_chkRO = nullptr, m_chkOpen = nullptr, m_btnAdvanced = nullptr;
    HWND m_lblType = nullptr, m_comboType = nullptr, m_lblMP = nullptr, m_editMP = nullptr;
    HWND m_lblDistro = nullptr, m_comboDistro = nullptr;
    HWND m_status = nullptr, m_progress = nullptr, m_btnLog = nullptr, m_btnCopy = nullptr, m_editLog = nullptr;
    HFONT m_font = nullptr, m_fontBold = nullptr, m_fontSmall = nullptr, m_fontIcon = nullptr, m_fontTitle = nullptr;

    bool m_advanced = false, m_logOpen = false;  // folded parts of the window
    std::set<int> m_expanded;                    // disks whose service partitions are shown

    // All of this belongs to the UI thread; workers talk to it through messages
    Operations m_ops;
    std::vector<DiskInfo> m_disks;
    std::vector<std::pair<std::wstring, bool>> m_distros;
    std::vector<Row> m_rows;
    Wizard m_wiz;
    bool m_busy = false;            // a connect, disconnect, eject or compaction is running
    bool m_scanning = false, m_scanAgain = false, m_scanned = false;
    bool m_scanFailed = false;      // the last list of disks could not be read, the one before is shown
    bool m_closeWhenIdle = false;
    std::atomic<int> m_threads{0};
};
