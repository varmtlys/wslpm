/*
 * wslpm — WSL Partition Manager, native C++ Win32 Application
 * Entry point with Common Controls initialization.
 */
#include "app.h"
#include "prefs.h"
#include <commctrl.h>

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int) {
    // One copy at a time: a second one could shut WSL down under the volumes of the first
    HANDLE single = CreateMutexW(nullptr, FALSE, AppWindow::CLASS_NAME);
    for (int i = 0; i < 300 && single && WaitForSingleObject(single, 100) == WAIT_TIMEOUT; i++) {
        HWND other = FindWindowW(AppWindow::CLASS_NAME, nullptr);
        if (!other || !IsWindowVisible(other)) continue;  // it is just starting, or finishing its work
        if (IsIconic(other)) ShowWindow(other, SW_RESTORE);
        SetForegroundWindow(other);
        return 0;
    }

    // Language and theme before the first window exists: the process app mode has to
    // be set while nothing is created yet, or the controls come up light.
    Prefs::load();
    Theme::initProcess();

    // The progress bar and the link; everything else is a standard control
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_STANDARD_CLASSES | ICC_PROGRESS_CLASS | ICC_LINK_CLASS | ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);

    // Register and create main window
    if (!AppWindow::Register(hInstance)) {
        Theme::messageBox(nullptr, tr(S_ERR_REGISTER_CLASS), tr(S_T_ERROR), MB_ICONERROR);
        return 1;
    }
    AppWindow app;
    if (!app.Create(hInstance)) {
        Theme::messageBox(nullptr, tr(S_ERR_CREATE_WINDOW), tr(S_T_ERROR), MB_ICONERROR);
        return 1;
    }

    // Message loop
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        if (IsDialogMessageW(app.hwnd(), &msg)) continue;  // Tab and the arrow keys
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
