#pragma once
#include "Task.hpp"

namespace Sentinel {

    class TelemetryTask : public TaskBase {
    public:
        // Priority 2 is higher than Heartbeat (1)
        TelemetryTask() : TaskBase("Telemetry", 1024, 2) {}

        void run() override;
    };

}