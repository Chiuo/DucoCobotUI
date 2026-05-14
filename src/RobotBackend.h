#pragma once

#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

#include "DucoCobot.h"

namespace duco_ui {

struct RobotSnapshot {
    bool connected = false;
    bool commandBusy = false;
    std::string endpoint;
    std::string sdkVersion = "4.6.0";
    std::string controllerVersion;
    std::string lastUpdateText;
    std::wstring lastErrorText;
    int robotState = -1;
    int robotError = 0;
    int globalSpeed = 0;
    int teachSpeed = 0;
    bool collision = false;
    int collisionAxis = -1;
    DucoRPC::RobotStatusList robotStatus;
    DucoRPC::IOStatusList ioStatus;
};

class RobotBackend {
public:
    typedef std::function<void()> UpdateCallback;
    typedef std::function<void(const std::wstring&)> LogCallback;

    RobotBackend();
    ~RobotBackend();

    void SetCallbacks(UpdateCallback on_update, LogCallback on_log);
    void SetPollInterval(int poll_interval_ms);
    void SetLogDirectory(const std::wstring& log_directory);

    std::wstring GetLogDirectory() const;
    RobotSnapshot GetSnapshot() const;

    void ConnectAsync(const std::string& ip, unsigned int port, int poll_interval_ms);
    void DisconnectAsync();

    void PowerOnAsync();
    void PowerOffAsync();
    void EnableAsync();
    void DisableAsync();
    void StopAsync();
    void PauseAsync();
    void ResumeAsync();
    void SwitchModeAsync(int mode);
    void TeachModeAsync(bool enable);
    void CollisionResetAsync();
    void SetTeachSpeedAsync(int speed);
    void SetGlobalSpeedAsync(int speed);

    void MoveJogAsync(const DucoRPC::MoveJogTaskParams& params, int global_speed = -1);
    void StopJogAsync();

    void RunPathAsync(const std::vector<DucoRPC::PathPoint>& points);
    void ClearPathAsync();
    void StopPathAsync();

    void SetStandardOutputAsync(int index, bool value);
    void SetToolOutputAsync(int index, bool value);

private:
    struct PendingTask {
        std::wstring name;
        std::function<void()> callback;
    };

    void StartWorker();
    void StopWorker();
    void WorkerLoop();
    void EnqueueTask(const std::wstring& name, const std::function<void()>& callback);

    void StartPolling();
    void StopPolling();
    void PollLoop();
    void RefreshSnapshotLocked();

    void AppendLog(const std::wstring& message);
    void NotifyUpdated();
    void EnsureLogDirectory();

    std::wstring logDirectory_;
    mutable std::mutex logMutex_;

    mutable std::mutex snapshotMutex_;
    RobotSnapshot snapshot_;

    mutable std::mutex robotMutex_;
    std::unique_ptr<DucoRPC::DucoCobot> robot_;

    std::thread workerThread_;
    std::thread pollThread_;

    std::mutex taskMutex_;
    std::condition_variable taskCv_;
    std::deque<PendingTask> taskQueue_;

    std::atomic<bool> stopWorker_;
    std::atomic<bool> stopPolling_;
    std::atomic<int> pollIntervalMs_;

    UpdateCallback onUpdate_;
    LogCallback onLog_;
};

std::wstring Utf8ToWide(const std::string& value);
std::string WideToUtf8(const std::wstring& value);

}  // namespace duco_ui
