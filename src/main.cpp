#include "MainWindow.h"

#include <Windows.h>

namespace {

void EnablePerMonitorDpiAwareness() {
    HMODULE user32 = LoadLibraryW(L"user32.dll");
    if (!user32) {
        return;
    }

    typedef BOOL(WINAPI* SetProcessDpiAwarenessContextProc)(HANDLE);
    SetProcessDpiAwarenessContextProc set_dpi_context =
        reinterpret_cast<SetProcessDpiAwarenessContextProc>(GetProcAddress(user32, "SetProcessDpiAwarenessContext"));
    if (set_dpi_context) {
        set_dpi_context(reinterpret_cast<HANDLE>(-4));
    }

    FreeLibrary(user32);
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show_command) {
    EnablePerMonitorDpiAwareness();

    duco_ui::MainWindow window;
    if (!window.Create(instance)) {
        MessageBoxW(NULL, L"主窗口创建失败。", L"Duco Robot Workbench", MB_ICONERROR | MB_OK);
        return 1;
    }

    ShowWindow(window.window_handle(), show_command);
    UpdateWindow(window.window_handle());

    MSG message = {};
    while (GetMessageW(&message, NULL, 0, 0)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return static_cast<int>(message.wParam);
}
