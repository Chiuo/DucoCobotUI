#pragma once

#include <Windows.h>
#include <CommCtrl.h>

#include <deque>
#include <mutex>
#include <string>
#include <vector>

#include "RobotBackend.h"

namespace duco_ui {

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    bool Create(HINSTANCE instance);
    HWND window_handle() const { return hwnd_; }

private:
    struct AppConfig {
        std::wstring ip;
        int port;
        int pollMs;
        int teachSpeed;
        std::wstring pathScript;
        std::wstring logDirectory;
    };

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam);
    static LRESULT CALLBACK JogButtonSubclassProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam,
                                                   UINT_PTR uIdSubclass, DWORD_PTR dwRefData);
    LRESULT HandleMessage(UINT message, WPARAM wparam, LPARAM lparam);

    bool OnCreate();
    void OnDestroy();
    void OnSize();
    void OnCommand(int control_id, int notify_code);
    void OnNotify(LPARAM lparam);
    void OnDpiChanged(WPARAM wparam, LPARAM lparam);

    void CreateControls();
    void CreateTopBar();
    void CreateTabs();
    void CreateOverviewPage();
    void CreateJogPage();
    void CreatePathPage();
    void CreateIoPage();
    void CreateLogPage();
    void CreateBottomBar();

    void LayoutControls();
    void LayoutTopBar(const RECT& client_rect);
    void LayoutPages(const RECT& client_rect);
    void LayoutBottomBar(const RECT& client_rect);
    void ShowActivePage();

    void ApplyFontToWindow(HWND child);
    void RefreshSnapshotView();
    void DrainPendingLogs();
    void AppendLogLine(const std::wstring& line);
    void AppendLogLineUiOnly(const std::wstring& line);

    void LoadConfig();
    void SaveConfig();
    std::wstring GetConfigPath() const;
    std::wstring GetExecutableDirectory() const;

    void HandleConnect();
    void HandleJogCommand(bool positive, int axis = 0);
    void HandleSetTeachSpeed();
    void HandleSetGlobalSpeed();
    void HandleRunPath();
    void HandleGetPose();
    void HandleSaveConfig();
    void HandleOpenLogDirectory();
    void UpdateConnectButtonState();
    void WriteLogFile(const std::wstring& line);

    void LoadDemoScript();
    std::vector<DucoRPC::PathPoint> ParsePathScript(bool* ok, std::wstring* error_text) const;

    std::wstring GetWindowTextString(HWND control) const;
    int GetEditInt(HWND control, int fallback_value) const;
    double GetEditDouble(HWND control, double fallback_value) const;
    void SetWindowTextString(HWND control, const std::wstring& text) const;

    int Scale(int value) const;
    HFONT CreateUiFont() const;

    HWND CreateLabel(HWND parent, int id, const wchar_t* text, DWORD style = 0);
    HWND CreateEdit(HWND parent, int id, DWORD style = 0, DWORD ex_style = WS_EX_CLIENTEDGE);
    HWND CreateButton(HWND parent, int id, const wchar_t* text, DWORD style = 0);
    HWND CreateCombo(HWND parent, int id);

    HWND hwnd_;
    HINSTANCE instance_;
    int dpi_;
    HFONT uiFont_;
    HBRUSH backgroundBrush_;
    HBRUSH panelBrush_;
    HBRUSH editBrush_;

    AppConfig config_;
    RobotBackend backend_;
    RobotSnapshot lastSnapshot_;

    std::mutex pendingLogMutex_;
    std::deque<std::wstring> pendingLogs_;
    bool suppressIoEvents_;

    HWND topPanel_;
    HWND tabControl_;
    HWND pages_[5];
    int activeTabIndex_;

    HWND ipLabel_;
    HWND ipEdit_;
    HWND portLabel_;
    HWND portEdit_;
    HWND pollLabel_;
    HWND pollEdit_;
    HWND saveConfigButton_;
    HWND connectButton_;
    HWND disconnectButton_;
    HWND powerOnButton_;
    HWND powerOffButton_;
    HWND enableButton_;
    HWND disableButton_;
    HWND stopButton_;
    HWND pauseButton_;
    HWND resumeButton_;
    HWND manualModeButton_;
    HWND autoModeButton_;
    HWND remoteModeButton_;
    HWND collisionResetButton_;
    HWND globalSpeedLabel_;
    HWND globalSpeedEdit_;
    HWND globalSpeedSetButton_;

    HWND overviewStatusEdit_;
    HWND overviewMotionEdit_;

    // Jog page - remote-controller style per-axis buttons
    HWND jogTypeLabel_;
    HWND jogTypeCombo_;
    HWND jogCoordLabel_;
    HWND jogCoordCombo_;
    HWND jogVelocityLabel_;
    HWND jogVelocityEdit_;
    HWND jogJointStepLabel_;
    HWND jogJointStepEdit_;
    HWND jogCartStepLabel_;
    HWND jogCartStepEdit_;
    HWND jogTeachSpeedLabel_;
    HWND jogTeachSpeedEdit_;
    HWND jogUseStepCheck_;
    HWND jogStopButton_;
    HWND teachStartButton_;
    HWND teachEndButton_;
    HWND teachSpeedButton_;
    // 6 axes, each with a label, + button, - button
    HWND jogAxisLabel_[6];
    HWND jogPositiveButton_[6];
    HWND jogNegativeButton_[6];

    HWND pathHintLabel_;
    HWND pathEdit_;
    HWND pathVelLabel_;
    HWND pathVelEdit_;
    HWND pathAccLabel_;
    HWND pathAccEdit_;
    HWND pathGetPoseButton_;
    HWND pathLoadDemoButton_;
    HWND pathClearTextButton_;
    HWND pathRunButton_;
    HWND pathStopButton_;
    HWND pathClearQueueButton_;

    HWND doChecks_[16];
    HWND toolChecks_[2];
    HWND ioInputsEdit_;
    HWND ioAnalogEdit_;

    HWND logInfoLabel_;
    HWND logEdit_;
    HWND logOpenDirButton_;
    HWND logClearViewButton_;

    // Bottom bar
    HWND bottomPanel_;
    HWND bottomLogEdit_;
};

}  // namespace duco_ui
