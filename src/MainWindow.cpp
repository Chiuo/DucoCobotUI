// 启用 Visual Styles (Common Controls v6)
#pragma comment(linker,"\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

#include "MainWindow.h"

#include <Windows.h>
#include <CommCtrl.h>
#include <Shellapi.h>
#include <Windowsx.h>
#include <uxtheme.h>
#include <vssym32.h>

#include <algorithm>
#include <cctype>
#include <cwchar>
#include <cwctype>
#include <fstream>
#include <sstream>

// Panel window subclass: forward WM_COMMAND from child controls to parent
#pragma comment(lib, "comctl32.lib")
static LRESULT CALLBACK PanelSubclassProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam,
                                          UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    if (msg == WM_COMMAND) {
        HWND parent = GetParent(hwnd);
        if (parent) {
            PostMessageW(parent, WM_COMMAND, wparam, lparam);
        }
        return 0;
    }
    return DefSubclassProc(hwnd, msg, wparam, lparam);
}

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "uxtheme.lib")

namespace duco_ui {

namespace {

const UINT kMsgSnapshotUpdated = WM_APP + 101;
const UINT kMsgLogUpdated = WM_APP + 102;

enum ControlId {
    IDC_TOP_PANEL = 100,
    IDC_TAB = 101,

    IDC_IP_EDIT = 1000,
    IDC_PORT_EDIT = 1001,
    IDC_POLL_EDIT = 1002,
    IDC_SAVE_CONFIG = 1003,
    IDC_CONNECT = 1004,
    IDC_DISCONNECT = 1005,
    IDC_POWER_ON = 1006,
    IDC_POWER_OFF = 1007,
    IDC_ENABLE = 1008,
    IDC_DISABLE = 1009,
    IDC_STOP = 1010,
    IDC_PAUSE = 1011,
    IDC_RESUME = 1012,
    IDC_MODE_MANUAL = 1013,
    IDC_MODE_AUTO = 1014,
    IDC_MODE_REMOTE = 1015,
    IDC_COLLISION_RESET = 1016,

    IDC_OVERVIEW_STATUS = 1100,
    IDC_OVERVIEW_MOTION = 1101,

    IDC_JOG_TYPE = 1200,
    IDC_JOG_AXIS = 1201,
    IDC_JOG_COORD = 1202,
    IDC_JOG_VELOCITY = 1203,
    IDC_JOG_JOINT_STEP = 1204,
    IDC_JOG_CART_STEP = 1205,
    IDC_JOG_TEACH_SPEED = 1206,
    IDC_JOG_USE_STEP = 1207,
    IDC_JOG_POSITIVE = 1208,
    IDC_JOG_NEGATIVE = 1209,
    IDC_JOG_STOP = 1210,
    IDC_TEACH_START = 1211,
    IDC_TEACH_END = 1212,
    IDC_TEACH_SPEED_SET = 1213,
    IDC_JOG_AXIS_POS = 1214,
    IDC_JOG_AXIS_NEG = 1220,

    IDC_PATH_HINT = 1300,
    IDC_PATH_EDIT = 1301,
    IDC_PATH_LOAD_DEMO = 1302,
    IDC_PATH_CLEAR_TEXT = 1303,
    IDC_PATH_RUN = 1304,
    IDC_PATH_STOP = 1305,
    IDC_PATH_CLEAR_QUEUE = 1306,

    IDC_IO_INPUTS = 1400,
    IDC_IO_ANALOG = 1401,
    IDC_IO_DO_BASE = 1500,
    IDC_IO_TOOL_BASE = 1600,

    IDC_PATH_GET_POSE = 1307,
    IDC_PATH_VEL = 1308,
    IDC_PATH_ACC = 1309,
    IDC_GLOBAL_SPEED_EDIT = 1020,
    IDC_GLOBAL_SPEED_SET = 1021,

    IDC_LOG_INFO = 1700,
    IDC_LOG_EDIT = 1701,
    IDC_LOG_OPEN_DIR = 1702,
    IDC_LOG_CLEAR_VIEW = 1703
};

std::wstring Trim(const std::wstring& value) {
    size_t start = 0;
    while (start < value.size() && iswspace(value[start])) {
        ++start;
    }
    size_t end = value.size();
    while (end > start && iswspace(value[end - 1])) {
        --end;
    }
    return value.substr(start, end - start);
}

std::vector<std::wstring> SplitLines(const std::wstring& value) {
    std::vector<std::wstring> lines;
    std::wstringstream ss(value);
    std::wstring line;
    while (std::getline(ss, line)) {
        if (!line.empty() && line[line.size() - 1] == L'\r') {
            line.erase(line.size() - 1);
        }
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::wstring> SplitCsv(const std::wstring& line) {
    std::vector<std::wstring> parts;
    std::wstring current;
    for (size_t i = 0; i < line.size(); ++i) {
        if (line[i] == L',') {
            parts.push_back(Trim(current));
            current.clear();
        } else {
            current.push_back(line[i]);
        }
    }
    parts.push_back(Trim(current));
    return parts;
}

std::wstring RobotStateText(int robot_state) {
    switch (robot_state) {
    case DucoRPC::SR_Start:
        return L"Start";
    case DucoRPC::SR_Initialize:
        return L"Initialize";
    case DucoRPC::SR_Logout:
        return L"Logout";
    case DucoRPC::SR_Login:
        return L"Login";
    case DucoRPC::SR_PowerOff:
        return L"PowerOff";
    case DucoRPC::SR_Disable:
        return L"Disable";
    case DucoRPC::SR_Enable:
        return L"Enable";
    default:
        return L"Unknown";
    }
}

bool TryParseDouble(const std::wstring& text, double* value) {
    if (!value) {
        return false;
    }
    wchar_t* end_ptr = NULL;
    const double result = wcstod(text.c_str(), &end_ptr);
    if (end_ptr == text.c_str()) {
        return false;
    }
    *value = result;
    return true;
}

bool TryParseInt(const std::wstring& text, int* value) {
    if (!value) {
        return false;
    }
    wchar_t* end_ptr = NULL;
    const long result = wcstol(text.c_str(), &end_ptr, 10);
    if (end_ptr == text.c_str()) {
        return false;
    }
    *value = static_cast<int>(result);
    return true;
}

std::wstring FormatVector(const std::vector<double>& values, const wchar_t* prefix, int precision) {
    std::wostringstream out;
    out.setf(std::ios::fixed);
    out.precision(precision);
    for (size_t i = 0; i < values.size(); ++i) {
        out << prefix << (i + 1) << L": " << values[i];
        if (i + 1 != values.size()) {
            out << L"\r\n";
        }
    }
    return out.str();
}

std::wstring FormatBoolVector(const std::vector<bool>& values, const wchar_t* prefix) {
    std::wostringstream out;
    for (size_t i = 0; i < values.size(); ++i) {
        out << prefix << (i + 1) << L": " << (values[i] ? L"ON" : L"OFF");
        if (i + 1 != values.size()) {
            out << L"\r\n";
        }
    }
    return out.str();
}

std::wstring JoinText(const std::vector<std::wstring>& lines) {
    std::wostringstream out;
    for (size_t i = 0; i < lines.size(); ++i) {
        out << lines[i];
        if (i + 1 != lines.size()) {
            out << L"\r\n";
        }
    }
    return out.str();
}

void ReplaceComboItems(HWND combo, const wchar_t* const* items, size_t count) {
    ComboBox_ResetContent(combo);
    for (size_t i = 0; i < count; ++i) {
        ComboBox_AddString(combo, items[i]);
    }
    ComboBox_SetCurSel(combo, 0);
}

}  // namespace

// Jog button subclass: press-to-move (WM_LBUTTONDOWN), release-to-stop (WM_LBUTTONUP)
// uIdSubclass: axis(0-5) for positive, axis+100 for negative
// dwRefData: pointer to MainWindow
LRESULT CALLBACK MainWindow::JogButtonSubclassProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam,
                                                    UINT_PTR uIdSubclass, DWORD_PTR dwRefData) {
    const int axis = (uIdSubclass >= 100) ? (uIdSubclass - 100) : uIdSubclass;
    const bool positive = (uIdSubclass < 100);
    auto* self = reinterpret_cast<MainWindow*>(dwRefData);

    if (msg == WM_LBUTTONDOWN) {
        if (self) {
            self->HandleJogCommand(positive, axis);
            SetCapture(hwnd);
        }
        return 0;
    }
    if (msg == WM_LBUTTONUP) {
        if (self && GetCapture() == hwnd) {
            self->backend_.StopJogAsync();
            ReleaseCapture();
        }
        return DefSubclassProc(hwnd, msg, wparam, lparam);
    }
    if (msg == WM_CAPTURECHANGED && reinterpret_cast<HWND>(lparam) != hwnd) {
        if (self) {
            self->backend_.StopJogAsync();
        }
        return DefSubclassProc(hwnd, msg, wparam, lparam);
    }
    return DefSubclassProc(hwnd, msg, wparam, lparam);
}

MainWindow::MainWindow()
    : hwnd_(NULL),
      instance_(NULL),
      dpi_(96),
      uiFont_(NULL),
      backgroundBrush_(CreateSolidBrush(RGB(248, 249, 250))),
      panelBrush_(CreateSolidBrush(RGB(255, 255, 255))),
      editBrush_(CreateSolidBrush(RGB(255, 255, 255))),
      suppressIoEvents_(false),
      topPanel_(NULL),
      tabControl_(NULL),
      activeTabIndex_(0),
      ipLabel_(NULL),
      ipEdit_(NULL),
      portLabel_(NULL),
      portEdit_(NULL),
      pollLabel_(NULL),
      pollEdit_(NULL),
      saveConfigButton_(NULL),
      connectButton_(NULL),
      disconnectButton_(NULL),
      powerOnButton_(NULL),
      powerOffButton_(NULL),
      enableButton_(NULL),
      disableButton_(NULL),
      stopButton_(NULL),
      pauseButton_(NULL),
      resumeButton_(NULL),
      manualModeButton_(NULL),
      autoModeButton_(NULL),
      remoteModeButton_(NULL),
      collisionResetButton_(NULL),
      globalSpeedLabel_(NULL),
      globalSpeedEdit_(NULL),
      globalSpeedSetButton_(NULL),
      overviewStatusEdit_(NULL),
      overviewMotionEdit_(NULL),
      jogTypeLabel_(NULL),
      jogTypeCombo_(NULL),
      // jogAxisLabel_ array
      /* jogAxisCombo removed */
      jogCoordLabel_(NULL),
      jogCoordCombo_(NULL),
      jogVelocityLabel_(NULL),
      jogVelocityEdit_(NULL),
      jogJointStepLabel_(NULL),
      jogJointStepEdit_(NULL),
      jogCartStepLabel_(NULL),
      jogCartStepEdit_(NULL),
      jogTeachSpeedLabel_(NULL),
      jogTeachSpeedEdit_(NULL),
      jogUseStepCheck_(NULL),
      // jogPositiveButton_ array
      /* jogNegativeButton_ removed */
      jogStopButton_(NULL),
      teachStartButton_(NULL),
      teachEndButton_(NULL),
      teachSpeedButton_(NULL),
      pathHintLabel_(NULL),
      pathEdit_(NULL),
      pathVelLabel_(NULL),
      pathVelEdit_(NULL),
      pathAccLabel_(NULL),
      pathAccEdit_(NULL),
      pathGetPoseButton_(NULL),
      pathLoadDemoButton_(NULL),
      pathClearTextButton_(NULL),
      pathRunButton_(NULL),
      pathStopButton_(NULL),
      pathClearQueueButton_(NULL),
      ioInputsEdit_(NULL),
      ioAnalogEdit_(NULL),
      logInfoLabel_(NULL),
      logEdit_(NULL),
      logOpenDirButton_(NULL),
      logClearViewButton_(NULL) {
    ZeroMemory(pages_, sizeof(pages_));
    ZeroMemory(doChecks_, sizeof(doChecks_));
    ZeroMemory(toolChecks_, sizeof(toolChecks_));
    ZeroMemory(jogAxisLabel_, sizeof(jogAxisLabel_));
    ZeroMemory(jogPositiveButton_, sizeof(jogPositiveButton_));
    ZeroMemory(jogNegativeButton_, sizeof(jogNegativeButton_));

    config_.ip = L"192.168.1.10";
    config_.port = 7003;
    config_.pollMs = 400;
    config_.teachSpeed = 50;
}

MainWindow::~MainWindow() {
    if (uiFont_) {
        DeleteObject(uiFont_);
    }
    if (backgroundBrush_) {
        DeleteObject(backgroundBrush_);
    }
    if (panelBrush_) {
        DeleteObject(panelBrush_);
    }
    if (editBrush_) {
        DeleteObject(editBrush_);
    }
}

bool MainWindow::Create(HINSTANCE instance) {
    instance_ = instance;

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainWindow::WindowProc;
    wc.hInstance = instance_;
    wc.lpszClassName = L"DucoWorkbenchMainWindow";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hbrBackground = backgroundBrush_;
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        return false;
    }

    hwnd_ = CreateWindowExW(
        0,
        wc.lpszClassName,
        L"Duco Robot Workbench",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        1500,
        920,
        NULL,
        NULL,
        instance_,
        this);

    return hwnd_ != NULL;
}

LRESULT CALLBACK MainWindow::WindowProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam) {
    MainWindow* self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (message == WM_NCCREATE) {
        CREATESTRUCTW* create = reinterpret_cast<CREATESTRUCTW*>(lparam);
        self = reinterpret_cast<MainWindow*>(create->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        self->hwnd_ = hwnd;
    }

    if (self) {
        return self->HandleMessage(message, wparam, lparam);
    }
    return DefWindowProcW(hwnd, message, wparam, lparam);
}

LRESULT MainWindow::HandleMessage(UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_CREATE:
        return OnCreate() ? 0 : -1;
    case WM_DESTROY:
        OnDestroy();
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        OnSize();
        return 0;
    case WM_COMMAND:
        OnCommand(LOWORD(wparam), HIWORD(wparam));
        return 0;
    case WM_NOTIFY:
        OnNotify(lparam);
        return 0;
    case WM_DPICHANGED:
        OnDpiChanged(wparam, lparam);
        return 0;
    case WM_GETMINMAXINFO: {
        MINMAXINFO* info = reinterpret_cast<MINMAXINFO*>(lparam);
        info->ptMinTrackSize.x = 1180;
        info->ptMinTrackSize.y = 760;
        return 0;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLORDLG:
    case WM_CTLCOLORBTN: {
        HDC dc = reinterpret_cast<HDC>(wparam);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(50, 60, 70));
        return reinterpret_cast<LRESULT>(panelBrush_);
    }
    case WM_CTLCOLOREDIT: {
        HDC dc = reinterpret_cast<HDC>(wparam);
        SetBkColor(dc, RGB(255, 255, 255));
        SetTextColor(dc, RGB(30, 30, 30));
        return reinterpret_cast<LRESULT>(editBrush_);
    }
    case WM_CTLCOLORLISTBOX: {
        HDC dc = reinterpret_cast<HDC>(wparam);
        SetBkColor(dc, RGB(255, 255, 255));
        SetTextColor(dc, RGB(30, 30, 30));
        return reinterpret_cast<LRESULT>(editBrush_);
    }
    case WM_ERASEBKGND:
        return 1;
    default:
        if (message == kMsgSnapshotUpdated) {
            RefreshSnapshotView();
            return 0;
        }
        if (message == kMsgLogUpdated) {
            DrainPendingLogs();
            return 0;
        }
        return DefWindowProcW(hwnd_, message, wparam, lparam);
    }
}

bool MainWindow::OnCreate() {
    dpi_ = GetDpiForWindow(hwnd_);
    uiFont_ = CreateUiFont();

    INITCOMMONCONTROLSEX icex = {};
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_WIN95_CLASSES | ICC_TAB_CLASSES;
    InitCommonControlsEx(&icex);

    LoadConfig();
    CreateControls();

    // Apply modern dark theme to controls where supported
    // Default Windows themes used for light appearance
    SendMessageW(tabControl_, WM_SETFONT, reinterpret_cast<WPARAM>(uiFont_), TRUE);

    ApplyFontToWindow(hwnd_);
    LayoutControls();
    ShowActivePage();

    backend_.SetCallbacks(
        [this]() {
            if (hwnd_) {
                PostMessageW(hwnd_, kMsgSnapshotUpdated, 0, 0);
            }
        },
        [this](const std::wstring& line) {
            {
                std::lock_guard<std::mutex> lock(pendingLogMutex_);
                pendingLogs_.push_back(line);
            }
            if (hwnd_) {
                PostMessageW(hwnd_, kMsgLogUpdated, 0, 0);
            }
        });
    backend_.SetLogDirectory(config_.logDirectory.empty() ? (GetExecutableDirectory() + L"\\logs") : config_.logDirectory);

    SetWindowTextString(ipEdit_, config_.ip);
    SetWindowTextString(portEdit_, std::to_wstring(config_.port));
    SetWindowTextString(pollEdit_, std::to_wstring(config_.pollMs));
    SetWindowTextString(jogVelocityEdit_, L"0.2");
    SetWindowTextString(jogJointStepEdit_, L"0.017453");
    SetWindowTextString(jogCartStepEdit_, L"0.001");
    SetWindowTextString(jogTeachSpeedEdit_, std::to_wstring(config_.teachSpeed));
    SetWindowTextString(globalSpeedEdit_, L"50");
    SetWindowTextString(pathVelEdit_, L"1.0");
    SetWindowTextString(pathAccEdit_, L"1.0");
    SetWindowTextString(pathEdit_, config_.pathScript.empty() ? L"" : config_.pathScript);
    if (config_.pathScript.empty()) {
        LoadDemoScript();
    }

    // Force combo boxes to repaint their selected text
    if (jogTypeCombo_) InvalidateRect(jogTypeCombo_, NULL, TRUE);
    if (jogCoordCombo_) InvalidateRect(jogCoordCombo_, NULL, TRUE);

    AppendLogLine(L"[启动] 日志会自动保存到: " + backend_.GetLogDirectory());
    RefreshSnapshotView();
    return true;
}

void MainWindow::OnDestroy() {
    SaveConfig();
}

void MainWindow::OnSize() {
    LayoutControls();
}

void MainWindow::OnCommand(int control_id, int notify_code) {
    if (notify_code == CBN_SELCHANGE && control_id == IDC_JOG_TYPE) {
        const int jog_type_index = ComboBox_GetCurSel(jogTypeCombo_);
        static const wchar_t* joint_names[] = {L"J1", L"J2", L"J3", L"J4", L"J5", L"J6"};
        static const wchar_t* cart_names[] = {L"X", L"Y", L"Z", L"RX", L"RY", L"RZ"};
        const wchar_t** names = (jog_type_index == 0) ? joint_names : cart_names;
        for (int i = 0; i < 6; ++i) {
            if (jogAxisLabel_[i]) {
                SetWindowTextW(jogAxisLabel_[i], names[i]);
            }
        }
        return;
    }

    // Per-axis jog buttons handled by JogButtonSubclassProc directly (press-to-move, release-to-stop)
    // BN_CLICKED from jog buttons falls through and is ignored here.

    if (notify_code != BN_CLICKED) {
        return;
    }

    if (control_id >= IDC_IO_DO_BASE && control_id < IDC_IO_DO_BASE + 16) {
        if (!suppressIoEvents_) {
            const int index = control_id - IDC_IO_DO_BASE + 1;
            const bool checked = Button_GetCheck(doChecks_[index - 1]) == BST_CHECKED;
            backend_.SetStandardOutputAsync(index, checked);
            AppendLogLine(std::wstring(L"[操作] DO") + std::to_wstring(index) + (checked ? L" ON" : L" OFF"));
        }
        return;
    }

    if (control_id >= IDC_IO_TOOL_BASE && control_id < IDC_IO_TOOL_BASE + 2) {
        if (!suppressIoEvents_) {
            const int index = control_id - IDC_IO_TOOL_BASE + 1;
            const bool checked = Button_GetCheck(toolChecks_[index - 1]) == BST_CHECKED;
            backend_.SetToolOutputAsync(index, checked);
            AppendLogLine(std::wstring(L"[操作] TO") + std::to_wstring(index) + (checked ? L" ON" : L" OFF"));
        }
        return;
    }

    switch (control_id) {
    case IDC_CONNECT:
        if (lastSnapshot_.connected) {
            AppendLogLine(L"[操作] 已经连接，请先断开。");
            break;
        }
        AppendLogLine(L"[操作] 正在连接机器人...");
        HandleConnect();
        break;
    case IDC_DISCONNECT:
        AppendLogLine(L"[操作] 正在断开连接...");
        backend_.DisconnectAsync();
        break;
    case IDC_SAVE_CONFIG:
        HandleSaveConfig();
        break;
    case IDC_POWER_ON:
        AppendLogLine(L"[操作] 上电");
        backend_.PowerOnAsync();
        break;
    case IDC_POWER_OFF:
        AppendLogLine(L"[操作] 下电");
        backend_.PowerOffAsync();
        break;
    case IDC_ENABLE:
        AppendLogLine(L"[操作] 使能");
        backend_.EnableAsync();
        break;
    case IDC_DISABLE:
        AppendLogLine(L"[操作] 去使能");
        backend_.DisableAsync();
        break;
    case IDC_STOP:
        AppendLogLine(L"[操作] 停止");
        backend_.StopAsync();
        break;
    case IDC_PAUSE:
        AppendLogLine(L"[操作] 暂停");
        backend_.PauseAsync();
        break;
    case IDC_RESUME:
        AppendLogLine(L"[操作] 恢复");
        backend_.ResumeAsync();
        break;
    case IDC_MODE_MANUAL:
        AppendLogLine(L"[操作] 切换手动模式");
        backend_.SwitchModeAsync(0);
        break;
    case IDC_MODE_AUTO:
        AppendLogLine(L"[操作] 切换自动模式");
        backend_.SwitchModeAsync(1);
        break;
    case IDC_MODE_REMOTE:
        AppendLogLine(L"[操作] 切换远程模式");
        backend_.SwitchModeAsync(2);
        break;
    case IDC_COLLISION_RESET:
        AppendLogLine(L"[操作] 碰撞复位");
        backend_.CollisionResetAsync();
        break;
    // per-axis jog buttons
    case IDC_JOG_STOP:
        AppendLogLine(L"[操作] 停止点动");
        backend_.StopJogAsync();
        break;
    case IDC_TEACH_START:
        AppendLogLine(L"[操作] 进入拖动示教");
        backend_.TeachModeAsync(true);
        break;
    case IDC_TEACH_END:
        AppendLogLine(L"[操作] 退出拖动示教");
        backend_.TeachModeAsync(false);
        break;
    case IDC_TEACH_SPEED_SET:
        AppendLogLine(L"[操作] 设置示教速度");
        HandleSetTeachSpeed();
        break;
    case IDC_GLOBAL_SPEED_SET:
        AppendLogLine(L"[操作] 设置全局速度");
        HandleSetGlobalSpeed();
        break;
    case IDC_PATH_LOAD_DEMO:
        AppendLogLine(L"[操作] 载入 Demo 路径脚本");
        LoadDemoScript();
        break;
    case IDC_PATH_GET_POSE:
        HandleGetPose();
        break;
    case IDC_PATH_CLEAR_TEXT:
        AppendLogLine(L"[操作] 清空路径文本");
        SetWindowTextString(pathEdit_, L"");
        break;
    case IDC_PATH_RUN:
        AppendLogLine(L"[操作] 开始执行路径");
        HandleRunPath();
        break;
    case IDC_PATH_STOP:
        AppendLogLine(L"[操作] 停止路径执行");
        backend_.StopPathAsync();
        break;
    case IDC_PATH_CLEAR_QUEUE:
        AppendLogLine(L"[操作] 清空控制器路径队列");
        backend_.ClearPathAsync();
        break;
    case IDC_LOG_OPEN_DIR:
        HandleOpenLogDirectory();
        break;
    case IDC_LOG_CLEAR_VIEW:
        SendMessageW(logEdit_, LB_RESETCONTENT, 0, 0);
        break;
    default:
        break;
    }
}

void MainWindow::OnNotify(LPARAM lparam) {
    NMHDR* header = reinterpret_cast<NMHDR*>(lparam);
    if (header->idFrom == IDC_TAB && header->code == TCN_SELCHANGE) {
        activeTabIndex_ = TabCtrl_GetCurSel(tabControl_);
        ShowActivePage();
        LayoutControls();
    }
}

void MainWindow::OnDpiChanged(WPARAM wparam, LPARAM lparam) {
    dpi_ = HIWORD(wparam);
    RECT* suggested = reinterpret_cast<RECT*>(lparam);
    SetWindowPos(
        hwnd_,
        NULL,
        suggested->left,
        suggested->top,
        suggested->right - suggested->left,
        suggested->bottom - suggested->top,
        SWP_NOZORDER | SWP_NOACTIVATE);

    if (uiFont_) {
        DeleteObject(uiFont_);
    }
    uiFont_ = CreateUiFont();
    ApplyFontToWindow(hwnd_);
    LayoutControls();
}

void MainWindow::CreateControls() {
    CreateTopBar();
    CreateTabs();
    CreateOverviewPage();
    CreateJogPage();
    CreatePathPage();
    CreateIoPage();
    CreateLogPage();
    CreateBottomBar();
}

void MainWindow::CreateTopBar() {
    topPanel_ = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE, 0, 0, 100, 100, hwnd_, reinterpret_cast<HMENU>(IDC_TOP_PANEL), instance_, NULL);
    SetWindowSubclass(topPanel_, PanelSubclassProc, 0, 0);

    ipLabel_ = CreateLabel(topPanel_, -1, L"机器人 IP");
    ipEdit_ = CreateEdit(topPanel_, IDC_IP_EDIT, ES_AUTOHSCROLL);
    portLabel_ = CreateLabel(topPanel_, -1, L"端口");
    portEdit_ = CreateEdit(topPanel_, IDC_PORT_EDIT, ES_AUTOHSCROLL);
    pollLabel_ = CreateLabel(topPanel_, -1, L"轮询(ms)");
    pollEdit_ = CreateEdit(topPanel_, IDC_POLL_EDIT, ES_AUTOHSCROLL);

    connectButton_ = CreateButton(topPanel_, IDC_CONNECT, L"🔗 连接");
    disconnectButton_ = CreateButton(topPanel_, IDC_DISCONNECT, L"⛔ 断开");
    saveConfigButton_ = CreateButton(topPanel_, IDC_SAVE_CONFIG, L"💾 保存配置");

    powerOnButton_ = CreateButton(topPanel_, IDC_POWER_ON, L"⚡ 上电");
    powerOffButton_ = CreateButton(topPanel_, IDC_POWER_OFF, L"🔌 下电");
    enableButton_ = CreateButton(topPanel_, IDC_ENABLE, L"✅ 使能");
    disableButton_ = CreateButton(topPanel_, IDC_DISABLE, L"❌ 去使能");
    stopButton_ = CreateButton(topPanel_, IDC_STOP, L"🛑 停止");
    pauseButton_ = CreateButton(topPanel_, IDC_PAUSE, L"⏸️ 暂停");
    resumeButton_ = CreateButton(topPanel_, IDC_RESUME, L"▶️ 恢复");
    manualModeButton_ = CreateButton(topPanel_, IDC_MODE_MANUAL, L"🧑 手动");
    autoModeButton_ = CreateButton(topPanel_, IDC_MODE_AUTO, L"🤖 自动");
    remoteModeButton_ = CreateButton(topPanel_, IDC_MODE_REMOTE, L"📡 远程");
    collisionResetButton_ = CreateButton(topPanel_, IDC_COLLISION_RESET, L"🔄 碰撞复位");
    globalSpeedLabel_ = CreateLabel(topPanel_, -1, L"全局速度%");
    globalSpeedEdit_ = CreateEdit(topPanel_, IDC_GLOBAL_SPEED_EDIT, ES_AUTOHSCROLL);
    globalSpeedSetButton_ = CreateButton(topPanel_, IDC_GLOBAL_SPEED_SET, L"⚙️ 设置速度");
}

void MainWindow::CreateTabs() {
    tabControl_ = CreateWindowExW(0, WC_TABCONTROLW, L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP, 0, 0, 100, 100, hwnd_, reinterpret_cast<HMENU>(IDC_TAB), instance_, NULL);
    TCITEMW item = {};
    item.mask = TCIF_TEXT;

    const wchar_t* titles[] = {L"📊 总览", L"🎮 点动调试", L"📍 路径执行", L"🔌 IO 调试", L"📋 日志"};
    for (int i = 0; i < 5; ++i) {
        item.pszText = const_cast<LPWSTR>(titles[i]);
        TabCtrl_InsertItem(tabControl_, i, &item);
        pages_[i] = CreateWindowExW(0, L"STATIC", L"", WS_CHILD | (i == 0 ? WS_VISIBLE : 0), 0, 0, 100, 100, hwnd_, NULL, instance_, NULL);
        SetWindowSubclass(pages_[i], PanelSubclassProc, 0, 0);
    }
}

void MainWindow::CreateOverviewPage() {
    overviewStatusEdit_ = CreateEdit(pages_[0], IDC_OVERVIEW_STATUS, ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL);
    overviewMotionEdit_ = CreateEdit(pages_[0], IDC_OVERVIEW_MOTION, ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL);
}

void MainWindow::CreateJogPage() {
    // Row 1: type, coord, settings
    jogTypeLabel_ = CreateLabel(pages_[1], -1, L"点动类型");
    jogTypeCombo_ = CreateCombo(pages_[1], IDC_JOG_TYPE);
    ComboBox_AddString(jogTypeCombo_, L"关节点动");
    ComboBox_AddString(jogTypeCombo_, L"空间点动");
    ComboBox_SetCurSel(jogTypeCombo_, 0);

    jogCoordLabel_ = CreateLabel(pages_[1], -1, L"参考系");
    jogCoordCombo_ = CreateCombo(pages_[1], IDC_JOG_COORD);
    ComboBox_AddString(jogCoordCombo_, L"世界");
    ComboBox_AddString(jogCoordCombo_, L"基座");
    ComboBox_AddString(jogCoordCombo_, L"工具");
    ComboBox_AddString(jogCoordCombo_, L"工件");
    ComboBox_SetCurSel(jogCoordCombo_, 1);

    jogVelocityLabel_ = CreateLabel(pages_[1], -1, L"速度%");
    jogVelocityEdit_ = CreateEdit(pages_[1], IDC_JOG_VELOCITY, ES_AUTOHSCROLL);
    jogJointStepLabel_ = CreateLabel(pages_[1], -1, L"关节步长");
    jogJointStepEdit_ = CreateEdit(pages_[1], IDC_JOG_JOINT_STEP, ES_AUTOHSCROLL);
    jogCartStepLabel_ = CreateLabel(pages_[1], -1, L"空间步长");
    jogCartStepEdit_ = CreateEdit(pages_[1], IDC_JOG_CART_STEP, ES_AUTOHSCROLL);
    jogTeachSpeedLabel_ = CreateLabel(pages_[1], -1, L"示教速度");
    jogTeachSpeedEdit_ = CreateEdit(pages_[1], IDC_JOG_TEACH_SPEED, ES_AUTOHSCROLL);

    // Remote-controller style: 6 axis rows with direct +/- buttons
    const wchar_t* joint_names[] = {L"J1", L"J2", L"J3", L"J4", L"J5", L"J6"};
    const wchar_t* cart_names[] = {L"X", L"Y", L"Z", L"RX", L"RY", L"RZ"};
    const wchar_t** axis_names = joint_names;
    for (int i = 0; i < 6; ++i) {
        jogAxisLabel_[i] = CreateLabel(pages_[1], -1, axis_names[i]);
        jogPositiveButton_[i] = CreateButton(pages_[1], IDC_JOG_AXIS_POS + i, L"➕ +");
        jogNegativeButton_[i] = CreateButton(pages_[1], IDC_JOG_AXIS_NEG + i, L"➖ -");
        // Subclass for press-to-move, release-to-stop
        SetWindowSubclass(jogPositiveButton_[i], MainWindow::JogButtonSubclassProc, i,
                          reinterpret_cast<DWORD_PTR>(this));
        SetWindowSubclass(jogNegativeButton_[i], MainWindow::JogButtonSubclassProc, i + 100,
                          reinterpret_cast<DWORD_PTR>(this));
    }

    // Control buttons row
    jogUseStepCheck_ = CreateButton(pages_[1], IDC_JOG_USE_STEP, L"👣 步进模式", BS_AUTOCHECKBOX);
    jogStopButton_ = CreateButton(pages_[1], IDC_JOG_STOP, L"🛑 停止点动");
    teachStartButton_ = CreateButton(pages_[1], IDC_TEACH_START, L"✋ 进入拖动");
    teachEndButton_ = CreateButton(pages_[1], IDC_TEACH_END, L"🔄 退出拖动");
    teachSpeedButton_ = CreateButton(pages_[1], IDC_TEACH_SPEED_SET, L"⚙️ 设置示教速度");
}

void MainWindow::CreatePathPage() {
    pathVelLabel_ = CreateLabel(pages_[2], -1, L"速度");
    pathVelEdit_ = CreateEdit(pages_[2], IDC_PATH_VEL, ES_AUTOHSCROLL);
    pathAccLabel_ = CreateLabel(pages_[2], -1, L"加速度");
    pathAccEdit_ = CreateEdit(pages_[2], IDC_PATH_ACC, ES_AUTOHSCROLL);
    pathHintLabel_ = CreateLabel(
        pages_[2],
        IDC_PATH_HINT,
        L"格式: J|L,q1..q6[,vel,acc,rad]",
        SS_LEFT);
    pathGetPoseButton_ = CreateButton(pages_[2], IDC_PATH_GET_POSE, L"📍 获取点位");
    pathLoadDemoButton_ = CreateButton(pages_[2], IDC_PATH_LOAD_DEMO, L"载入示例");
    pathClearTextButton_ = CreateButton(pages_[2], IDC_PATH_CLEAR_TEXT, L"清空文本");
    pathRunButton_ = CreateButton(pages_[2], IDC_PATH_RUN, L"执行路径");
    pathStopButton_ = CreateButton(pages_[2], IDC_PATH_STOP, L"停止路径");
    pathClearQueueButton_ = CreateButton(pages_[2], IDC_PATH_CLEAR_QUEUE, L"清空队列");
    pathEdit_ = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
        0, 0, 100, 100, pages_[2],
        reinterpret_cast<HMENU>(IDC_PATH_EDIT), instance_, NULL);
}

void MainWindow::CreateIoPage() {
    for (int i = 0; i < 16; ++i) {
        std::wstring label = L"DO" + std::to_wstring(i + 1);
        doChecks_[i] = CreateButton(pages_[3], IDC_IO_DO_BASE + i, label.c_str(), BS_AUTOCHECKBOX);
    }
    for (int i = 0; i < 2; ++i) {
        std::wstring label = L"TO" + std::to_wstring(i + 1);
        toolChecks_[i] = CreateButton(pages_[3], IDC_IO_TOOL_BASE + i, label.c_str(), BS_AUTOCHECKBOX);
    }
    ioInputsEdit_ = CreateEdit(pages_[3], IDC_IO_INPUTS, ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL);
    ioAnalogEdit_ = CreateEdit(pages_[3], IDC_IO_ANALOG, ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL);
}

void MainWindow::CreateLogPage() {
    logInfoLabel_ = CreateLabel(pages_[4], IDC_LOG_INFO, L"日志显示会自动落盘保存，便于调试追溯。");
    logEdit_ = CreateWindowExW(0, L"LISTBOX", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP |
        LBS_NOSEL | LBS_DISABLENOSCROLL | LBS_NOTIFY,
        0, 0, 100, 100, pages_[4],
        reinterpret_cast<HMENU>(IDC_LOG_EDIT), instance_, NULL);
    logOpenDirButton_ = CreateButton(pages_[4], IDC_LOG_OPEN_DIR, L"打开日志目录");
    logClearViewButton_ = CreateButton(pages_[4], IDC_LOG_CLEAR_VIEW, L"清空窗口");
}

void MainWindow::CreateBottomBar() {
    bottomPanel_ = CreateWindowExW(0, L"STATIC", L"",
        WS_CHILD | WS_VISIBLE | SS_NOTIFY,
        0, 0, 100, Scale(72), hwnd_, NULL, instance_, NULL);
    SetWindowSubclass(bottomPanel_, PanelSubclassProc, 0, 0);
    bottomLogEdit_ = CreateWindowExW(0, L"LISTBOX", L"",
        WS_CHILD | WS_VISIBLE | LBS_NOSEL | LBS_DISABLENOSCROLL,
        0, 0, 100, Scale(68), bottomPanel_,
        reinterpret_cast<HMENU>(100), instance_, NULL);
    // Set a tall font for the bottom bar
    SendMessageW(bottomLogEdit_, WM_SETFONT, reinterpret_cast<WPARAM>(uiFont_), TRUE);
}

void MainWindow::LayoutControls() {
    if (!hwnd_ || !topPanel_ || !tabControl_) {
        return;
    }

    RECT client = {};
    GetClientRect(hwnd_, &client);
    LayoutTopBar(client);
    LayoutPages(client);
    LayoutBottomBar(client);
}

void MainWindow::LayoutBottomBar(const RECT& client_rect) {
    const int margin = Scale(12);
    const int bar_h = Scale(72);
    const int bottom = client_rect.bottom;
    const int bar_y = bottom - bar_h;
    MoveWindow(bottomPanel_, 0, bar_y, client_rect.right, bar_h, TRUE);
    // Bottom log shows last 5 lines
    MoveWindow(bottomLogEdit_, margin, Scale(4), client_rect.right - margin * 2, bar_h - Scale(8), TRUE);
}

void MainWindow::LayoutTopBar(const RECT& client_rect) {
    const int margin = Scale(12);
    const int panel_height = Scale(144);
    const int label_width = Scale(74);
    const int edit_width = Scale(150);
    const int small_edit_width = Scale(88);
    const int button_width = Scale(96);
    const int control_height = Scale(30);
    const int row_gap = Scale(10);
    const int col_gap = Scale(8);

    MoveWindow(topPanel_, margin, margin, client_rect.right - margin * 2, panel_height, TRUE);

    int x = margin;
    int y = Scale(12);
    MoveWindow(ipLabel_, x, y + Scale(6), label_width, control_height, TRUE);
    x += label_width;
    MoveWindow(ipEdit_, x, y, edit_width, control_height, TRUE);
    x += edit_width + col_gap;

    MoveWindow(portLabel_, x, y + Scale(6), Scale(44), control_height, TRUE);
    x += Scale(44);
    MoveWindow(portEdit_, x, y, small_edit_width, control_height, TRUE);
    x += small_edit_width + col_gap;

    MoveWindow(pollLabel_, x, y + Scale(6), label_width, control_height, TRUE);
    x += label_width;
    MoveWindow(pollEdit_, x, y, small_edit_width, control_height, TRUE);
    x += small_edit_width + col_gap;

    MoveWindow(connectButton_, x, y, button_width, control_height, TRUE);
    x += button_width + col_gap;
    MoveWindow(disconnectButton_, x, y, button_width, control_height, TRUE);
    x += button_width + col_gap;
    MoveWindow(saveConfigButton_, x, y, button_width + Scale(18), control_height, TRUE);

    y += control_height + row_gap;
    x = margin;

    HWND buttons[] = {
        powerOnButton_, powerOffButton_, enableButton_, disableButton_, stopButton_, pauseButton_,
        resumeButton_, manualModeButton_, autoModeButton_, remoteModeButton_, collisionResetButton_};
    const int widths[] = {
        button_width, button_width, button_width, button_width, button_width, button_width,
        button_width, button_width, button_width, button_width, button_width + Scale(24)};
    for (size_t i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
        MoveWindow(buttons[i], x, y, widths[i], control_height, TRUE);
        x += widths[i] + col_gap;
    }

    // Row 3: 全局速度
    y += control_height + row_gap;
    x = margin;
    MoveWindow(globalSpeedLabel_, x, y + Scale(6), Scale(90), control_height, TRUE);
    x += Scale(90);
    MoveWindow(globalSpeedEdit_, x, y, Scale(80), control_height, TRUE);
    x += Scale(80) + col_gap;
    MoveWindow(globalSpeedSetButton_, x, y, Scale(116), control_height, TRUE);

    const int tab_y = margin + panel_height + margin;
    const int bottom_bar_h = Scale(72);
    MoveWindow(tabControl_, margin, tab_y, client_rect.right - margin * 2, client_rect.bottom - tab_y - margin - bottom_bar_h, TRUE);
}

void MainWindow::LayoutPages(const RECT&) {
    RECT tab_rect = {};
    GetClientRect(tabControl_, &tab_rect);
    TabCtrl_AdjustRect(tabControl_, FALSE, &tab_rect);
    MapWindowPoints(tabControl_, hwnd_, reinterpret_cast<LPPOINT>(&tab_rect), 2);

    for (int i = 0; i < 5; ++i) {
        MoveWindow(pages_[i], tab_rect.left, tab_rect.top, tab_rect.right - tab_rect.left, tab_rect.bottom - tab_rect.top, TRUE);
    }

    const int margin = Scale(12);
    const int button_h = Scale(30);
    const int edit_h = Scale(30);
    const int page_w = tab_rect.right - tab_rect.left;
    const int page_h = tab_rect.bottom - tab_rect.top;

    MoveWindow(overviewStatusEdit_, margin, margin, (page_w - margin * 3) / 2, page_h - margin * 2, TRUE);
    MoveWindow(overviewMotionEdit_, margin * 2 + (page_w - margin * 3) / 2, margin, (page_w - margin * 3) / 2, page_h - margin * 2, TRUE);

    // === Jog page: 紧凑布局 ===
    const int left_col_w = Scale(250);
    const int right_col_w = page_w - left_col_w - margin * 3;
    const int l_label_w = Scale(75);
    const int l_combo_w = left_col_w - l_label_w - Scale(4);
    const int l_edit_w = Scale(65);
    const int row_gap = Scale(4);
    const int axis_label_w = Scale(32);
    const int axis_btn_w = Scale(62);
    const int axis_col_w = (right_col_w - margin) / 2;

    int ly = margin;

    // 左列第1行: 类型
    MoveWindow(jogTypeLabel_, margin, ly + Scale(6), l_label_w, button_h, TRUE);
    MoveWindow(jogTypeCombo_, margin + l_label_w, ly, l_combo_w, edit_h + Scale(200), TRUE);
    ly += button_h + row_gap;

    // 左列第2行: 参考系
    MoveWindow(jogCoordLabel_, margin, ly + Scale(6), l_label_w, button_h, TRUE);
    MoveWindow(jogCoordCombo_, margin + l_label_w, ly, l_combo_w, edit_h + Scale(200), TRUE);
    ly += button_h + row_gap;

    // Left col row 3: velocity
    MoveWindow(jogVelocityLabel_, margin, ly + Scale(6), Scale(50), button_h, TRUE);
    MoveWindow(jogVelocityEdit_, margin + Scale(50), ly, Scale(65), edit_h, TRUE);
    ly += button_h + row_gap;

    // Left col row 4: joint step + cart step
    {
        const int sw = Scale(64);
        const int ew = (left_col_w - sw * 2) / 2;
        MoveWindow(jogJointStepLabel_, margin, ly + Scale(6), sw, button_h, TRUE);
        MoveWindow(jogJointStepEdit_, margin + sw, ly, ew, edit_h, TRUE);
        MoveWindow(jogCartStepLabel_, margin + sw + ew, ly + Scale(6), sw, button_h, TRUE);
        MoveWindow(jogCartStepEdit_, margin + sw + ew + sw, ly, ew, edit_h, TRUE);
    }
    ly += button_h + row_gap;

    // Left col row 5: teach speed + set button
    MoveWindow(jogTeachSpeedLabel_, margin, ly + Scale(6), Scale(72), button_h, TRUE);
    MoveWindow(jogTeachSpeedEdit_, margin + Scale(72), ly, Scale(55), edit_h, TRUE);
    MoveWindow(teachSpeedButton_, margin + Scale(72) + Scale(55) + Scale(4), ly, Scale(110), button_h, TRUE);
    // Step checkbox below
    MoveWindow(jogUseStepCheck_, margin, ly + button_h + row_gap, Scale(140), button_h, TRUE);

    // 右列: 6轴按钮 (3行x2列), 每轴: 标签 [+] [-]
    const int ax = margin + left_col_w + margin;
    const int axis_row_h = button_h + Scale(6);
    for (int i = 0; i < 6; ++i) {
        const int col = i / 3;           // 0=第一列(J1,J2,J3), 1=第二列(J4,J5,J6)
        const int row = i % 3;           // 0=第1行, 1=第2行, 2=第3行
        const int aax = ax + col * (axis_col_w + margin);
        const int aay = margin + row * axis_row_h;
        MoveWindow(jogAxisLabel_[i], aax, aay + Scale(6), axis_label_w, button_h, TRUE);
        // [+] 靠近标签, [-] 在右侧
        MoveWindow(jogPositiveButton_[i], aax + axis_label_w + Scale(4), aay, axis_btn_w, button_h, TRUE);
        MoveWindow(jogNegativeButton_[i], aax + axis_label_w + Scale(4) + axis_btn_w + Scale(4), aay, axis_btn_w, button_h, TRUE);
    }

    // 底部控制按钮 (横跨整个宽度,放在轴按钮下方)
    const int control_y = margin + 3 * axis_row_h + Scale(8);
    MoveWindow(jogStopButton_, ax, control_y, Scale(110), button_h, TRUE);
    MoveWindow(teachStartButton_, ax + Scale(116), control_y, Scale(110), button_h, TRUE);
    MoveWindow(teachEndButton_, ax + Scale(232), control_y, Scale(110), button_h, TRUE);

    // === 路径执行页面 ===
    int py = margin;
    // 第1行: 速度/加速度设置 + 格式提示
    MoveWindow(pathVelLabel_, margin, py + Scale(6), Scale(45), button_h, TRUE);
    MoveWindow(pathVelEdit_, margin + Scale(45), py, Scale(60), edit_h, TRUE);
    MoveWindow(pathAccLabel_, margin + Scale(45) + Scale(60) + Scale(6), py + Scale(6), Scale(55), button_h, TRUE);
    MoveWindow(pathAccEdit_, margin + Scale(45) + Scale(60) + Scale(6) + Scale(55), py, Scale(60), edit_h, TRUE);
    MoveWindow(pathHintLabel_, margin + Scale(45) + Scale(60) + Scale(6) + Scale(55) + Scale(60) + Scale(8), py + Scale(6), page_w - (margin + Scale(45) + Scale(60) + Scale(6) + Scale(55) + Scale(60) + Scale(8) + margin), button_h, TRUE);
    py += edit_h + Scale(6);

    // 第2行: 功能按钮
    MoveWindow(pathGetPoseButton_, margin, py, Scale(110), button_h, TRUE);
    MoveWindow(pathLoadDemoButton_, margin + Scale(114), py, Scale(96), button_h, TRUE);
    MoveWindow(pathClearTextButton_, margin + Scale(214), py, Scale(80), button_h, TRUE);
    MoveWindow(pathRunButton_, margin + Scale(298), py, Scale(90), button_h, TRUE);
    MoveWindow(pathStopButton_, margin + Scale(392), py, Scale(90), button_h, TRUE);
    MoveWindow(pathClearQueueButton_, margin + Scale(486), py, Scale(110), button_h, TRUE);
    py += button_h + Scale(6);

    // 第3行: 路径编辑器 (剩余空间)
    MoveWindow(pathEdit_, margin, py, page_w - margin * 2, page_h - py - margin, TRUE);

    int io_x = margin;
    int io_y = margin;
    const int io_box_w = Scale(80);
    const int io_gap = Scale(8);
    for (int i = 0; i < 16; ++i) {
        const int col = i % 8;
        const int row = i / 8;
        MoveWindow(doChecks_[i], io_x + col * (io_box_w + io_gap), io_y + row * (button_h + io_gap), io_box_w, button_h, TRUE);
    }
    for (int i = 0; i < 2; ++i) {
        MoveWindow(toolChecks_[i], io_x + i * (io_box_w + io_gap), io_y + Scale(76), io_box_w, button_h, TRUE);
    }
    MoveWindow(ioInputsEdit_, margin, Scale(126), (page_w - margin * 3) / 2, page_h - Scale(138), TRUE);
    MoveWindow(ioAnalogEdit_, margin * 2 + (page_w - margin * 3) / 2, Scale(126), (page_w - margin * 3) / 2, page_h - Scale(138), TRUE);

    MoveWindow(logInfoLabel_, margin, margin, page_w - margin * 2, Scale(24), TRUE);
    MoveWindow(logOpenDirButton_, margin, margin + Scale(30), Scale(124), button_h, TRUE);
    MoveWindow(logClearViewButton_, margin + Scale(134), margin + Scale(30), Scale(100), button_h, TRUE);
    MoveWindow(logEdit_, margin, margin + Scale(70), page_w - margin * 2, page_h - Scale(82), TRUE);
}

void MainWindow::ShowActivePage() {
    for (int i = 0; i < 5; ++i) {
        ShowWindow(pages_[i], i == activeTabIndex_ ? SW_SHOW : SW_HIDE);
    }
}

void MainWindow::ApplyFontToWindow(HWND child) {
    if (!child) {
        return;
    }
    SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(uiFont_), TRUE);
    HWND sub = GetWindow(child, GW_CHILD);
    while (sub) {
        ApplyFontToWindow(sub);
        sub = GetWindow(sub, GW_HWNDNEXT);
    }
}

void MainWindow::RefreshSnapshotView() {
    lastSnapshot_ = backend_.GetSnapshot();

    std::vector<std::wstring> status_lines;
    status_lines.push_back(L"连接状态: " + std::wstring(lastSnapshot_.connected ? L"已连接" : L"未连接"));
    status_lines.push_back(L"目标地址: " + Utf8ToWide(lastSnapshot_.endpoint));
    status_lines.push_back(L"SDK 版本: " + Utf8ToWide(lastSnapshot_.sdkVersion));
    status_lines.push_back(L"控制器版本: " + Utf8ToWide(lastSnapshot_.controllerVersion));
    status_lines.push_back(L"机器人状态: " + RobotStateText(lastSnapshot_.robotState) + L" (" + std::to_wstring(lastSnapshot_.robotState) + L")");
    status_lines.push_back(L"错误码: " + std::to_wstring(lastSnapshot_.robotError));
    status_lines.push_back(L"碰撞状态: " + std::wstring(lastSnapshot_.collision ? L"是" : L"否"));
    status_lines.push_back(L"碰撞关节: " + std::to_wstring(lastSnapshot_.collisionAxis));
    status_lines.push_back(L"全局速度: " + std::to_wstring(lastSnapshot_.globalSpeed));
    status_lines.push_back(L"示教速度: " + std::to_wstring(lastSnapshot_.teachSpeed));
    status_lines.push_back(L"命令忙碌: " + std::wstring(lastSnapshot_.commandBusy ? L"是" : L"否"));
    status_lines.push_back(L"最近更新时间: " + Utf8ToWide(lastSnapshot_.lastUpdateText));
    if (!lastSnapshot_.lastErrorText.empty()) {
        status_lines.push_back(L"最近异常: " + lastSnapshot_.lastErrorText);
    }
    SetWindowTextString(overviewStatusEdit_, JoinText(status_lines));

    std::vector<std::wstring> motion_lines;
    motion_lines.push_back(L"实际关节位置");
    motion_lines.push_back(FormatVector(lastSnapshot_.robotStatus.jointActualPosition, L"J", 6));
    motion_lines.push_back(L"");
    motion_lines.push_back(L"实际 TCP 位姿");
    motion_lines.push_back(FormatVector(lastSnapshot_.robotStatus.cartActualPosition, L"P", 6));
    motion_lines.push_back(L"");
    motion_lines.push_back(L"关节温度");
    motion_lines.push_back(FormatVector(lastSnapshot_.robotStatus.jointTemperature, L"T", 2));
    SetWindowTextString(overviewMotionEdit_, JoinText(motion_lines));

    suppressIoEvents_ = true;
    for (int i = 0; i < 16; ++i) {
        const bool value = i < static_cast<int>(lastSnapshot_.ioStatus.digitalOutputs.size()) && lastSnapshot_.ioStatus.digitalOutputs[i];
        Button_SetCheck(doChecks_[i], value ? BST_CHECKED : BST_UNCHECKED);
    }
    for (int i = 0; i < 2; ++i) {
        const bool value = i < static_cast<int>(lastSnapshot_.ioStatus.toolIOOut.size()) && lastSnapshot_.ioStatus.toolIOOut[i];
        Button_SetCheck(toolChecks_[i], value ? BST_CHECKED : BST_UNCHECKED);
    }
    suppressIoEvents_ = false;

    std::vector<std::wstring> io_lines;
    io_lines.push_back(L"控制柜数字输入");
    io_lines.push_back(FormatBoolVector(lastSnapshot_.ioStatus.digitalInputs, L"DI"));
    io_lines.push_back(L"");
    io_lines.push_back(L"工具数字输入");
    io_lines.push_back(FormatBoolVector(lastSnapshot_.ioStatus.toolIOIn, L"TI"));
    SetWindowTextString(ioInputsEdit_, JoinText(io_lines));

    std::vector<std::wstring> analog_lines;
    analog_lines.push_back(L"模拟电压输入");
    analog_lines.push_back(FormatVector(lastSnapshot_.ioStatus.analogVoltageInputs, L"AV", 3));
    analog_lines.push_back(L"");
    analog_lines.push_back(L"模拟电流输入");
    analog_lines.push_back(FormatVector(lastSnapshot_.ioStatus.analogCurrentInputs, L"AI", 3));
    analog_lines.push_back(L"");
    analog_lines.push_back(L"Bool 输出寄存器");
    analog_lines.push_back(FormatBoolVector(lastSnapshot_.ioStatus.boolRegisterOutputs, L"BO"));
    SetWindowTextString(ioAnalogEdit_, JoinText(analog_lines));
}

void MainWindow::DrainPendingLogs() {
    // Backend logs come from AppendLog which already wrote to file
    // Only update the UI to avoid double file-writes
    std::deque<std::wstring> lines;
    {
        std::lock_guard<std::mutex> lock(pendingLogMutex_);
        lines.swap(pendingLogs_);
    }

    while (!lines.empty()) {
        AppendLogLineUiOnly(lines.front());
        lines.pop_front();
    }
}

void MainWindow::WriteLogFile(const std::wstring& line) {
    // Write directly to log file
    const std::wstring log_dir = config_.logDirectory.empty()
        ? (GetExecutableDirectory() + L"\\logs") : config_.logDirectory;
    CreateDirectoryW(log_dir.c_str(), NULL);
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t stamp[32] = {};
    swprintf_s(stamp, L"%04u%02u%02u", st.wYear, st.wMonth, st.wDay);
    const std::wstring log_path = log_dir + L"\\" + stamp + L".log";
    std::ofstream out(WideToUtf8(log_path).c_str(), std::ios::app | std::ios::out);
    if (out.is_open()) {
        out << WideToUtf8(line) << "\r\n";
    }
}

void MainWindow::AppendLogLineUiOnly(const std::wstring& line) {
    // Add to main log listbox (UI only, no file write)
    if (logEdit_) {
        const int count = static_cast<int>(SendMessageW(logEdit_, LB_GETCOUNT, 0, 0));
        if (count > 5000) {
            SendMessageW(logEdit_, LB_DELETESTRING, 0, 0);
        }
        const int idx = static_cast<int>(SendMessageW(logEdit_, LB_ADDSTRING, 0,
            reinterpret_cast<LPARAM>(line.c_str())));
        if (idx >= 0) {
            RECT rc = {};
            GetClientRect(logEdit_, &rc);
            const int item_h = static_cast<int>(SendMessageW(logEdit_, LB_GETITEMHEIGHT, 0, 0));
            const int visible = item_h > 0 ? (rc.bottom - rc.top) / item_h : 1;
            const int top = (idx >= visible) ? (idx - visible + 1) : 0;
            SendMessageW(logEdit_, LB_SETTOPINDEX, top, 0);
        }
    }

    // Add to bottom bar listbox (keep last 3 lines)
    if (bottomLogEdit_) {
        const int bcount = static_cast<int>(SendMessageW(bottomLogEdit_, LB_GETCOUNT, 0, 0));
        if (bcount >= 5) {
            SendMessageW(bottomLogEdit_, LB_DELETESTRING, 0, 0);
        }
        SendMessageW(bottomLogEdit_, LB_ADDSTRING, 0,
            reinterpret_cast<LPARAM>(line.c_str()));
        const int bcnt = static_cast<int>(SendMessageW(bottomLogEdit_, LB_GETCOUNT, 0, 0));
        if (bcnt > 0) {
            SendMessageW(bottomLogEdit_, LB_SETTOPINDEX, bcnt - 1, 0);
        }
    }
}

void MainWindow::AppendLogLine(const std::wstring& line) {
    // Save to .log file with timestamp
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t tbuf[32] = {};
    swprintf_s(tbuf, L"[%04u-%02u-%02u %02u:%02u:%02u] ",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    WriteLogFile(std::wstring(tbuf) + line);

    // Add to UI
    AppendLogLineUiOnly(line);
}

void MainWindow::LoadConfig() {
    config_.logDirectory = GetExecutableDirectory() + L"\\logs";
    std::ifstream in(WideToUtf8(GetConfigPath()).c_str(), std::ios::in);
    if (!in.is_open()) {
        return;
    }

    std::string line;
    bool in_script = false;
    std::wstring path_script;
    while (std::getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        if (line == "[PathScript]") {
            in_script = true;
            continue;
        }
        if (line == "[/PathScript]") {
            in_script = false;
            continue;
        }
        if (in_script) {
            path_script += Utf8ToWide(line) + L"\r\n";
            continue;
        }

        const size_t pos = line.find('=');
        if (pos == std::string::npos) {
            continue;
        }
        const std::wstring key = Utf8ToWide(line.substr(0, pos));
        const std::wstring value = Utf8ToWide(line.substr(pos + 1));
        if (key == L"ip") {
            config_.ip = value;
        } else if (key == L"port") {
            config_.port = _wtoi(value.c_str());
        } else if (key == L"poll_ms") {
            config_.pollMs = _wtoi(value.c_str());
        } else if (key == L"teach_speed") {
            config_.teachSpeed = _wtoi(value.c_str());
        } else if (key == L"log_dir") {
            config_.logDirectory = value;
        }
    }
    config_.pathScript = path_script;
}

void MainWindow::SaveConfig() {
    config_.ip = GetWindowTextString(ipEdit_);
    config_.port = GetEditInt(portEdit_, 7003);
    config_.pollMs = GetEditInt(pollEdit_, 400);
    config_.teachSpeed = GetEditInt(jogTeachSpeedEdit_, 50);
    config_.pathScript = GetWindowTextString(pathEdit_);
    if (config_.logDirectory.empty()) {
        config_.logDirectory = GetExecutableDirectory() + L"\\logs";
    }

    std::ofstream out(WideToUtf8(GetConfigPath()).c_str(), std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        return;
    }
    out << "ip=" << WideToUtf8(config_.ip) << "\n";
    out << "port=" << config_.port << "\n";
    out << "poll_ms=" << config_.pollMs << "\n";
    out << "teach_speed=" << config_.teachSpeed << "\n";
    out << "log_dir=" << WideToUtf8(config_.logDirectory) << "\n";
    out << "[PathScript]\n";
    out << WideToUtf8(config_.pathScript);
    if (config_.pathScript.empty() || config_.pathScript[config_.pathScript.size() - 1] != L'\n') {
        out << "\n";
    }
    out << "[/PathScript]\n";
}

std::wstring MainWindow::GetConfigPath() const {
    return GetExecutableDirectory() + L"\\DucoWorkbench.ini";
}

std::wstring MainWindow::GetExecutableDirectory() const {
    wchar_t module_path[MAX_PATH] = {};
    GetModuleFileNameW(NULL, module_path, MAX_PATH);
    std::wstring path = module_path;
    const size_t pos = path.find_last_of(L"\\/");
    if (pos == std::wstring::npos) {
        return L".";
    }
    return path.substr(0, pos);
}

void MainWindow::HandleConnect() {
    config_.ip = GetWindowTextString(ipEdit_);
    config_.port = GetEditInt(portEdit_, 7003);
    config_.pollMs = GetEditInt(pollEdit_, 400);
    backend_.SetLogDirectory(config_.logDirectory.empty() ? GetExecutableDirectory() + L"\\logs" : config_.logDirectory);
    backend_.ConnectAsync(WideToUtf8(config_.ip), static_cast<unsigned int>(config_.port), config_.pollMs);
    // 连接后自动设置全局速度（排队在连接任务之后执行）
    const int gs = GetEditInt(globalSpeedEdit_, 50);
    if (gs >= 1 && gs <= 100) {
        backend_.SetGlobalSpeedAsync(gs);
    }
}

void MainWindow::HandleJogCommand(bool positive, int axis) {
    DucoRPC::MoveJogTaskParams params = {};
    params.jog_direction = positive ? 0 : 1;
    params.jog_type = ComboBox_GetCurSel(jogTypeCombo_) == 0 ? 2 : 1;
    params.axis_num = axis;
    params.vel = GetEditDouble(jogVelocityEdit_, 0.2);
    params.jog_coordinate = ComboBox_GetCurSel(jogCoordCombo_);
    params.use_step = Button_GetCheck(jogUseStepCheck_) == BST_CHECKED;
    params.step_jointValue = GetEditDouble(jogJointStepEdit_, 0.017453);
    params.step_cartvalue = GetEditDouble(jogCartStepEdit_, 0.001);

    const int gs = GetEditInt(globalSpeedEdit_, 50);
    const wchar_t* axis_names[] = {L"J1", L"J2", L"J3", L"J4", L"J5", L"J6"};
    AppendLogLine(L"[点动] 轴=" + std::wstring(axis_names[axis]) +
                  L" 方向=" + (positive ? L"+" : L"-") +
                  L" 速度=" + std::to_wstring(params.vel) +
                  L" 全局速度=" + std::to_wstring(gs) +
                  L" 类型=" + (params.jog_type == 2 ? L"关节" : L"空间"));

    backend_.MoveJogAsync(params, gs);
}

void MainWindow::HandleSetTeachSpeed() {
    const int teach_speed = GetEditInt(jogTeachSpeedEdit_, 50);
    backend_.SetTeachSpeedAsync(teach_speed);
}

void MainWindow::HandleSetGlobalSpeed() {
    const int speed_val = GetEditInt(globalSpeedEdit_, 50);
    if (speed_val < 1 || speed_val > 100) {
        AppendLogLine(L"[操作] 全局速度必须在 1-100 之间");
        return;
    }
    backend_.SetGlobalSpeedAsync(speed_val);
    AppendLogLine(L"[操作] 全局速度已设置为 " + std::to_wstring(speed_val) + L"%");
}

void MainWindow::HandleGetPose() {
    // 读取当前机器人位置, 格式化为路径行追加到编辑器
    const auto& pos = lastSnapshot_.robotStatus.jointActualPosition;
    if (pos.size() < 6) {
        AppendLogLine(L"[操作] 未获取到关节位置, 请先连接机器人");
        return;
    }
    // 读取路径速度/加速度设置, 作为默认值
    const double defVel = GetEditDouble(pathVelEdit_, 0.0);
    const double defAcc = GetEditDouble(pathAccEdit_, 0.0);

    std::wstring line = L"J";
    for (int i = 0; i < 6 && i < static_cast<int>(pos.size()); ++i) {
        wchar_t buf[64] = {};
        swprintf_s(buf, L",%.6f", pos[i]);
        line += buf;
    }
    if (defVel > 0.0) {
        wchar_t buf[32] = {};
        swprintf_s(buf, L",%.3f", defVel);
        line += buf;
        if (defAcc > 0.0) {
            wchar_t buf2[32] = {};
            swprintf_s(buf2, L",%.3f", defAcc);
            line += buf2;
            line += L",0";
        }
    }
    line += L"\r\n";

    // 追加到编辑器末尾
    const std::wstring current = GetWindowTextString(pathEdit_);
    SetWindowTextString(pathEdit_, current + line);
    // 将光标移到末尾
    SendMessageW(pathEdit_, EM_SETSEL, static_cast<WPARAM>(-1), static_cast<LPARAM>(-1));
    AppendLogLine(L"[操作] 已获取当前点位并写入路径");
}

void MainWindow::HandleRunPath() {
    bool ok = false;
    std::wstring error_text;
    std::vector<DucoRPC::PathPoint> points = ParsePathScript(&ok, &error_text);
    if (!ok) {
        MessageBoxW(hwnd_, error_text.c_str(), L"路径格式错误", MB_ICONWARNING | MB_OK);
        return;
    }

    // 如果设置了路径全局速度/加速度, 覆盖所有点
    const double pathVel = GetEditDouble(pathVelEdit_, 0.0);
    const double pathAcc = GetEditDouble(pathAccEdit_, 0.0);
    if (pathVel > 0.0 || pathAcc > 0.0) {
        for (auto& pt : points) {
            if (pathVel > 0.0) pt.vel = pathVel;
            if (pathAcc > 0.0) pt.acc = pathAcc;
        }
        AppendLogLine(L"[操作] 使用全局速度/加速度覆盖路径点参数");
    }

    backend_.RunPathAsync(points);
}

void MainWindow::HandleSaveConfig() {
    SaveConfig();
    AppendLogLine(L"[配置] 配置已保存。");
}

void MainWindow::HandleOpenLogDirectory() {
    const std::wstring log_dir = backend_.GetLogDirectory();
    // Ensure directory exists before opening
    CreateDirectoryW(log_dir.c_str(), NULL);
    ShellExecuteW(hwnd_, L"open", log_dir.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

void MainWindow::LoadDemoScript() {
    const wchar_t* script =
        L"J,-0.505447,0.223751,1.362404,1.576556,-0.516268,3.123441,1,1,0\r\n"
        L"J,-0.505552,0.276896,2.159321,0.659560,-0.516268,3.169343,1,1,0\r\n"
        L"J,-0.139626,0.223751,1.362404,1.576556,1.534319,3.123441,1,1,0\r\n"
        L"J,-0.505447,0.223751,1.362404,1.576556,-0.516268,3.123441,1,1,0\r\n";
    SetWindowTextString(pathEdit_, script);
}

std::vector<DucoRPC::PathPoint> MainWindow::ParsePathScript(bool* ok, std::wstring* error_text) const {
    std::vector<DucoRPC::PathPoint> points;
    if (ok) {
        *ok = false;
    }
    if (error_text) {
        error_text->clear();
    }

    const std::wstring content = GetWindowTextString(pathEdit_);
    const std::vector<std::wstring> lines = SplitLines(content);
    for (size_t line_index = 0; line_index < lines.size(); ++line_index) {
        const std::wstring line = Trim(lines[line_index]);
        if (line.empty() || line[0] == L'#' || line[0] == L';') {
            continue;
        }

        const std::vector<std::wstring> parts = SplitCsv(line);
        if (parts.size() < 7) {
            if (error_text) {
                *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行字段不足。";
            }
            return points;
        }

        DucoRPC::PathPoint point;
        if (parts[0] == L"J" || parts[0] == L"j") {
            point.type = 0;
        } else if (parts[0] == L"L" || parts[0] == L"l") {
            point.type = 1;
        } else {
            if (error_text) {
                *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行类型必须是 J 或 L。";
            }
            return points;
        }
        point.vel = 1.0;
        point.acc = 1.0;
        point.rad = 0.0;
        point.tool.clear();
        point.wobj.clear();

        for (size_t i = 1; i <= 6; ++i) {
            double value = 0.0;
            if (!TryParseDouble(parts[i], &value)) {
                if (error_text) {
                    *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行第 " + std::to_wstring(i) + L" 个数值无效。";
                }
                return points;
            }
            point.point.push_back(value);
        }

        if (parts.size() >= 8) {
            if (!TryParseDouble(parts[7], &point.vel)) {
                if (error_text) {
                    *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行速度参数无效。";
                }
                return points;
            }
        }
        if (parts.size() >= 9) {
            if (!TryParseDouble(parts[8], &point.acc)) {
                if (error_text) {
                    *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行加速度参数无效。";
                }
                return points;
            }
        }
        if (parts.size() >= 10) {
            if (!TryParseDouble(parts[9], &point.rad)) {
                if (error_text) {
                    *error_text = L"第 " + std::to_wstring(line_index + 1) + L" 行融合半径参数无效。";
                }
                return points;
            }
        }
        if (parts.size() >= 11) {
            point.tool = WideToUtf8(parts[10]);
        }
        if (parts.size() >= 12) {
            point.wobj = WideToUtf8(parts[11]);
        }
        points.push_back(point);
    }

    if (points.empty()) {
        if (error_text) {
            *error_text = L"路径文本为空，请先输入或载入示例。";
        }
        return points;
    }

    if (ok) {
        *ok = true;
    }
    return points;
}

std::wstring MainWindow::GetWindowTextString(HWND control) const {
    if (!control) {
        return std::wstring();
    }
    const int length = GetWindowTextLengthW(control);
    std::wstring result(length + 1, L'\0');
    if (length > 0) {
        GetWindowTextW(control, &result[0], length + 1);
        result.resize(length);
    } else {
        result.clear();
    }
    return result;
}

int MainWindow::GetEditInt(HWND control, int fallback_value) const {
    int value = fallback_value;
    if (!TryParseInt(GetWindowTextString(control), &value)) {
        return fallback_value;
    }
    return value;
}

double MainWindow::GetEditDouble(HWND control, double fallback_value) const {
    double value = fallback_value;
    if (!TryParseDouble(GetWindowTextString(control), &value)) {
        return fallback_value;
    }
    return value;
}

void MainWindow::SetWindowTextString(HWND control, const std::wstring& text) const {
    if (control) {
        SetWindowTextW(control, text.c_str());
    }
}

int MainWindow::Scale(int value) const {
    return MulDiv(value, dpi_, 96);
}

HFONT MainWindow::CreateUiFont() const {
    return CreateFontW(
        -MulDiv(10, dpi_, 72),
        0,
        0,
        0,
        FW_NORMAL,
        FALSE,
        FALSE,
        FALSE,
        DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        L"Segoe UI");
}

HWND MainWindow::CreateLabel(HWND parent, int id, const wchar_t* text, DWORD style) {
    return CreateWindowExW(
        0,
        L"STATIC",
        text,
        WS_CHILD | WS_VISIBLE | SS_NOPREFIX | style,
        0,
        0,
        100,
        20,
        parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance_,
        NULL);
}

HWND MainWindow::CreateEdit(HWND parent, int id, DWORD style, DWORD ex_style) {
    return CreateWindowExW(
        ex_style,
        L"EDIT",
        L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | style,
        0,
        0,
        100,
        24,
        parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance_,
        NULL);
}

HWND MainWindow::CreateButton(HWND parent, int id, const wchar_t* text, DWORD style) {
    return CreateWindowExW(
        0,
        L"BUTTON",
        text,
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON | style,
        0,
        0,
        100,
        28,
        parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance_,
        NULL);
}

HWND MainWindow::CreateCombo(HWND parent, int id) {
    return CreateWindowExW(
        0,
        WC_COMBOBOXW,
        L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWN,
        0,
        0,
        100,
        200,
        parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        instance_,
        NULL);
}

}  // namespace duco_ui
