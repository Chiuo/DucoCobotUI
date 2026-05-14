#include "RobotBackend.h"

#include <Windows.h>
#include <Shlwapi.h>

#include <chrono>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

#pragma comment(lib, "Shlwapi.lib")

namespace duco_ui {

namespace {

std::wstring CurrentTimeText() {
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t buffer[64] = {};
    swprintf_s(
        buffer,
        L"%04u-%02u-%02u %02u:%02u:%02u",
        st.wYear,
        st.wMonth,
        st.wDay,
        st.wHour,
        st.wMinute,
        st.wSecond);
    return buffer;
}

std::wstring CurrentDateStamp() {
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t buffer[32] = {};
    swprintf_s(buffer, L"%04u%02u%02u", st.wYear, st.wMonth, st.wDay);
    return buffer;
}

std::wstring JoinPath(const std::wstring& lhs, const std::wstring& rhs) {
    if (lhs.empty()) {
        return rhs;
    }
    if (lhs[lhs.size() - 1] == L'\\' || lhs[lhs.size() - 1] == L'/') {
        return lhs + rhs;
    }
    return lhs + L"\\" + rhs;
}

std::wstring StateToText(int robot_state) {
    using namespace DucoRPC;
    switch (robot_state) {
    case SR_Start:
        return L"Start";
    case SR_Initialize:
        return L"Initialize";
    case SR_Logout:
        return L"Logout";
    case SR_Login:
        return L"Login";
    case SR_PowerOff:
        return L"PowerOff";
    case SR_Disable:
        return L"Disable";
    case SR_Enable:
        return L"Enable";
    default:
        return L"Unknown";
    }
}

}  // namespace

std::wstring Utf8ToWide(const std::string& value) {
    if (value.empty()) {
        return std::wstring();
    }

    const int size = MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, NULL, 0);
    if (size <= 0) {
        return std::wstring(value.begin(), value.end());
    }

    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, value.c_str(), -1, &result[0], size);
    result.resize(size - 1);
    return result;
}

std::string WideToUtf8(const std::wstring& value) {
    if (value.empty()) {
        return std::string();
    }

    const int size = WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, NULL, 0, NULL, NULL);
    if (size <= 0) {
        return std::string(value.begin(), value.end());
    }

    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, value.c_str(), -1, &result[0], size, NULL, NULL);
    result.resize(size - 1);
    return result;
}

RobotBackend::RobotBackend()
    : stopWorker_(false),
      stopPolling_(true),
      pollIntervalMs_(400),
      onUpdate_(),
      onLog_() {
    wchar_t module_path[MAX_PATH] = {};
    GetModuleFileNameW(NULL, module_path, MAX_PATH);
    PathRemoveFileSpecW(module_path);
    logDirectory_ = JoinPath(module_path, L"logs");
    EnsureLogDirectory();
    StartWorker();
}

RobotBackend::~RobotBackend() {
    DisconnectAsync();
    StopWorker();
    StopPolling();
}

void RobotBackend::SetCallbacks(UpdateCallback on_update, LogCallback on_log) {
    onUpdate_ = on_update;
    onLog_ = on_log;
}

void RobotBackend::SetPollInterval(int poll_interval_ms) {
    if (poll_interval_ms < 100) {
        poll_interval_ms = 100;
    }
    pollIntervalMs_.store(poll_interval_ms);
}

void RobotBackend::SetLogDirectory(const std::wstring& log_directory) {
    if (!log_directory.empty()) {
        logDirectory_ = log_directory;
        EnsureLogDirectory();
    }
}

std::wstring RobotBackend::GetLogDirectory() const {
    return logDirectory_;
}

RobotSnapshot RobotBackend::GetSnapshot() const {
    std::lock_guard<std::mutex> lock(snapshotMutex_);
    return snapshot_;
}

void RobotBackend::ConnectAsync(const std::string& ip, unsigned int port, int poll_interval_ms) {
    SetPollInterval(poll_interval_ms);
    EnqueueTask(L"连接机器人", [this, ip, port]() {
        StopPolling();

        {
            std::lock_guard<std::mutex> lock(robotMutex_);
            robot_.reset(new DucoRPC::DucoCobot(ip, port));
            const int32_t result = robot_->open();
            if (result != 0) {
                {
                    std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
                    snapshot_.connected = false;
                    snapshot_.endpoint.clear();
                    snapshot_.lastErrorText = L"连接失败，请检查 IP、端口和机器人控制器状态。";
                }
                AppendLog(L"连接失败: " + Utf8ToWide(ip) + L":" + std::to_wstring(port));
                robot_.reset();
                NotifyUpdated();
                return;
            }

            {
                std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
                snapshot_.connected = true;
                snapshot_.endpoint = ip + ":" + std::to_string(port);
                snapshot_.lastErrorText.clear();
            }
        }

        AppendLog(L"已连接到机器人: " + Utf8ToWide(ip) + L":" + std::to_wstring(port));
        StartPolling();
        NotifyUpdated();
    });
}

void RobotBackend::DisconnectAsync() {
    EnqueueTask(L"断开连接", [this]() {
        StopPolling();
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (robot_) {
            try {
                robot_->close();
                AppendLog(L"机器人连接已关闭。");
            } catch (...) {
                AppendLog(L"关闭连接时出现异常，已强制释放会话。");
            }
        }
        robot_.reset();

        {
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_ = RobotSnapshot();
            snapshot_.lastErrorText = L"当前未连接机器人。";
        }
        NotifyUpdated();
    });
}

void RobotBackend::PowerOnAsync() {
    EnqueueTask(L"上电", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"上电失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->power_on(true);
        AppendLog(L"上电指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::PowerOffAsync() {
    EnqueueTask(L"下电", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"下电失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->power_off(true);
        AppendLog(L"下电指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::EnableAsync() {
    EnqueueTask(L"使能", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"使能失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->enable(true);
        AppendLog(L"使能指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::DisableAsync() {
    EnqueueTask(L"去使能", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"去使能失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->disable(true);
        AppendLog(L"去使能指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::StopAsync() {
    EnqueueTask(L"停止", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"停止失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->stop(true);
        AppendLog(L"停止指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::PauseAsync() {
    EnqueueTask(L"暂停", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"暂停失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->pause(true);
        AppendLog(L"暂停指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::ResumeAsync() {
    EnqueueTask(L"恢复", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"恢复失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->resume(true);
        AppendLog(L"恢复指令返回: " + std::to_wstring(result));
    });
}

void RobotBackend::SwitchModeAsync(int mode) {
    EnqueueTask(L"切换模式", [this, mode]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"切换模式失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->switch_mode(mode);
        AppendLog(L"模式切换返回: " + std::to_wstring(result));
    });
}

void RobotBackend::TeachModeAsync(bool enable) {
    EnqueueTask(enable ? L"进入拖动" : L"退出拖动", [this, enable]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"拖动模式切换失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = enable ? robot_->teach_mode(false) : robot_->end_teach_mode(false);
        AppendLog((enable ? L"进入拖动模式返回: " : L"退出拖动模式返回: ") + std::to_wstring(result));
    });
}

void RobotBackend::CollisionResetAsync() {
    EnqueueTask(L"碰撞复位", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"碰撞复位失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->collision_detection_reset();
        AppendLog(L"碰撞复位返回: " + std::to_wstring(result));
    });
}

void RobotBackend::SetTeachSpeedAsync(int speed) {
    EnqueueTask(L"设置示教速度", [this, speed]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"设置示教速度失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->set_teach_speed(speed);
        AppendLog(L"示教速度设置返回: " + std::to_wstring(result));
    });
}

void RobotBackend::SetGlobalSpeedAsync(int speed) {
    EnqueueTask(L"设置全局速度", [this, speed]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"设置全局速度失败: 当前未连接机器人。");
            return;
        }
        if (speed < 1 || speed > 100) {
            AppendLog(L"全局速度必须在 1-100 之间");
            return;
        }
        const int32_t result = robot_->speed(static_cast<double>(speed));
        AppendLog(L"全局速度设置返回: " + std::to_wstring(result) + L" (设置值: " + std::to_wstring(speed) + L"%)");
    });
}

void RobotBackend::MoveJogAsync(const DucoRPC::MoveJogTaskParams& params, int global_speed) {
    EnqueueTask(L"点动", [this, params, global_speed]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"点动失败: 当前未连接机器人。");
            return;
        }
        // 先设置全局速度，确保点动速度参数不被子全局速度限制
        if (global_speed >= 1 && global_speed <= 100) {
            robot_->speed(static_cast<double>(global_speed));
        }
        const int32_t result = robot_->move_jog(params, false);
        AppendLog(L"点动: 速度=" + std::to_wstring(params.vel) +
                  L" 全局速度=" + std::to_wstring(global_speed) +
                  L" 返回=" + std::to_wstring(result));
    });
}

void RobotBackend::StopJogAsync() {
    EnqueueTask(L"停止点动", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"停止点动失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->stop_manual_move(true);
        AppendLog(L"停止点动返回: " + std::to_wstring(result));
    });
}

void RobotBackend::RunPathAsync(const std::vector<DucoRPC::PathPoint>& points) {
    EnqueueTask(L"执行路径", [this, points]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"执行路径失败: 当前未连接机器人。");
            return;
        }

        // 先停止任何正在执行的路径
        robot_->stop_move_by_path();
        AppendLog(L"停止当前路径");

        int32_t result = robot_->clear_path();
        AppendLog(L"清空路径返回: " + std::to_wstring(result));

        result = robot_->add_path_points(points);
        AppendLog(L"添加路径点返回: " + std::to_wstring(result));
        if (result != DucoRPC::ST_Finished) {
            return;
        }

        result = robot_->start_move_by_path();
        AppendLog(L"路径执行返回: " + std::to_wstring(result));
    });
}

void RobotBackend::ClearPathAsync() {
    EnqueueTask(L"清空路径", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"清空路径失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->clear_path();
        AppendLog(L"清空路径返回: " + std::to_wstring(result));
    });
}

void RobotBackend::StopPathAsync() {
    EnqueueTask(L"停止路径", [this]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"停止路径失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->stop_move_by_path();
        AppendLog(L"停止路径返回: " + std::to_wstring(result));
    });
}

void RobotBackend::SetStandardOutputAsync(int index, bool value) {
    EnqueueTask(L"设置控制柜输出", [this, index, value]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"设置 DO 失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->set_standard_digital_out(static_cast<int16_t>(index), value, true);
        AppendLog(L"DO" + std::to_wstring(index) + (value ? L"=ON " : L"=OFF ") + L"返回: " + std::to_wstring(result));
    });
}

void RobotBackend::SetToolOutputAsync(int index, bool value) {
    EnqueueTask(L"设置工具输出", [this, index, value]() {
        std::lock_guard<std::mutex> lock(robotMutex_);
        if (!robot_) {
            AppendLog(L"设置工具输出失败: 当前未连接机器人。");
            return;
        }
        const int32_t result = robot_->set_tool_digital_out(static_cast<int16_t>(index), value, true);
        AppendLog(L"TO" + std::to_wstring(index) + (value ? L"=ON " : L"=OFF ") + L"返回: " + std::to_wstring(result));
    });
}

void RobotBackend::StartWorker() {
    workerThread_ = std::thread(&RobotBackend::WorkerLoop, this);
}

void RobotBackend::StopWorker() {
    stopWorker_.store(true);
    taskCv_.notify_all();
    if (workerThread_.joinable()) {
        workerThread_.join();
    }
}

void RobotBackend::WorkerLoop() {
    while (!stopWorker_.load()) {
        PendingTask task;
        {
            std::unique_lock<std::mutex> lock(taskMutex_);
            taskCv_.wait(lock, [this]() { return stopWorker_.load() || !taskQueue_.empty(); });
            if (stopWorker_.load() && taskQueue_.empty()) {
                break;
            }
            task = taskQueue_.front();
            taskQueue_.pop_front();
        }

        {
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.commandBusy = true;
        }
        NotifyUpdated();

        try {
            AppendLog(L"开始执行: " + task.name);
            task.callback();
        } catch (const std::exception& ex) {
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.lastErrorText = L"任务异常: " + Utf8ToWide(ex.what());
            AppendLog(snapshot_.lastErrorText);
        } catch (...) {
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.lastErrorText = L"发生未知异常。";
            AppendLog(snapshot_.lastErrorText);
        }

        {
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.commandBusy = false;
        }
        NotifyUpdated();
    }
}

void RobotBackend::EnqueueTask(const std::wstring& name, const std::function<void()>& callback) {
    {
        std::lock_guard<std::mutex> lock(taskMutex_);
        taskQueue_.push_back(PendingTask{name, callback});
    }
    taskCv_.notify_one();
}

void RobotBackend::StartPolling() {
    StopPolling();
    stopPolling_.store(false);
    pollThread_ = std::thread(&RobotBackend::PollLoop, this);
}

void RobotBackend::StopPolling() {
    stopPolling_.store(true);
    if (pollThread_.joinable()) {
        pollThread_.join();
    }
}

void RobotBackend::PollLoop() {
    int poll_error_count = 0;
    while (!stopPolling_.load()) {
        try {
            std::lock_guard<std::mutex> lock(robotMutex_);
            if (robot_) {
                RefreshSnapshotLocked();
                poll_error_count = 0; // reset on success
            }
        } catch (const std::exception& ex) {
            ++poll_error_count;
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.connected = false;
            snapshot_.lastErrorText = L"轮询失败: " + Utf8ToWide(ex.what());
            // Only log first failure and then every 10th to reduce noise
            if (poll_error_count <= 1 || poll_error_count % 10 == 0) {
                AppendLog(snapshot_.lastErrorText);
            }
        } catch (...) {
            ++poll_error_count;
            std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
            snapshot_.connected = false;
            snapshot_.lastErrorText = L"轮询时发生未知异常。";
            if (poll_error_count <= 1 || poll_error_count % 10 == 0) {
                AppendLog(snapshot_.lastErrorText);
            }
        }

        NotifyUpdated();
        std::this_thread::sleep_for(std::chrono::milliseconds(pollIntervalMs_.load()));
    }
}

void RobotBackend::RefreshSnapshotLocked() {
    if (!robot_) {
        return;
    }

    RobotSnapshot snapshot_copy = GetSnapshot();
    snapshot_copy.connected = true;
    snapshot_copy.lastUpdateText = WideToUtf8(CurrentTimeText());
    snapshot_copy.lastErrorText.clear();

    robot_->getRobotStatus(snapshot_copy.robotStatus);
    robot_->getRobotIOStatus(snapshot_copy.ioStatus);
    snapshot_copy.robotState = snapshot_copy.robotStatus.robotState;
    snapshot_copy.robotError = snapshot_copy.robotStatus.robotError;
    snapshot_copy.collision = snapshot_copy.robotStatus.collision;
    snapshot_copy.collisionAxis = snapshot_copy.robotStatus.collisionAxis;
    snapshot_copy.globalSpeed = robot_->get_global_speed();
    snapshot_copy.teachSpeed = robot_->get_teach_speed();
    robot_->get_robot_version(snapshot_copy.controllerVersion);

    {
        std::lock_guard<std::mutex> snapshot_lock(snapshotMutex_);
        snapshot_ = snapshot_copy;
    }
}

void RobotBackend::AppendLog(const std::wstring& message) {
    const std::wstring line = L"[" + CurrentTimeText() + L"] " + message;

    {
        std::lock_guard<std::mutex> lock(logMutex_);
        EnsureLogDirectory();
        const std::wstring log_file = JoinPath(logDirectory_, CurrentDateStamp() + L".log");
        std::ofstream out(WideToUtf8(log_file).c_str(), std::ios::app | std::ios::out);
        if (out.is_open()) {
            out << WideToUtf8(line) << "\r\n";
        }
    }

    if (onLog_) {
        onLog_(line);
    }
}

void RobotBackend::NotifyUpdated() {
    if (onUpdate_) {
        onUpdate_();
    }
}

void RobotBackend::EnsureLogDirectory() {
    if (!logDirectory_.empty()) {
        CreateDirectoryW(logDirectory_.c_str(), NULL);
    }
}

}  // namespace duco_ui
