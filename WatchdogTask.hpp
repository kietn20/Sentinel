#pragma once
#include "Task.hpp"

namespace Sentinel {
    class WatchdogTask : public TaskBase {
    public:
        // Priority 4: The highest in our system
        WatchdogTask() : TaskBase("Watchdog", 1024, 4) {}
        void run() override;
    };
}