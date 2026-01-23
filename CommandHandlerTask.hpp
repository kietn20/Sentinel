#pragma once
#include "Task.hpp"
#include "Commands.hpp"
#include "queue.h"

namespace Sentinel {

    class CommandHandlerTask : public TaskBase {
    public:
        // Priority 3 (Higher than Telemetry and Heartbeat)
        // Command processing is usually high priority in satellites.
        CommandHandlerTask() : TaskBase("CmdHandler", 1024, 3) {}

        void run() override;

        // Public method to allow other tasks to send commands
        bool sendCommand(CommandID cmd);

    private:
        QueueHandle_t _cmdQueue = nullptr;
    };
}