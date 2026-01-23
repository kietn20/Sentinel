#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include "FreeRTOS.h"
#include "task.h"

// 3. Then our local project headers
#include "Task.hpp" // Ensure this matches your TaskBase header name exactly
#include "CommandHandlerTask.hpp"

namespace Sentinel {
    class UplinkTask : public TaskBase {
    public:
        // Priority 3 (Same as Command Handler)
        UplinkTask(CommandHandlerTask& cmdHandler)
            : TaskBase("Uplink", 2048, 3), _cmdHandler(cmdHandler) {}

        void run() override;

    private:
        CommandHandlerTask& _cmdHandler;
        void initializeSockets();
    };
}