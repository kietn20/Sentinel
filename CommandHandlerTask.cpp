#include "CommandHandlerTask.hpp"
#include "semphr.h"
#include "Mutex.hpp"
#include <iostream>

//extern SemaphoreHandle_t g_logMutex; // OLD WAY

extern Sentinel::Mutex g_logLogger; // NEW WAY


namespace Sentinel {
    void CommandHandlerTask::run() {
        _cmdQueue = xQueueCreate(10, sizeof(CommandID));
        if (_cmdQueue == nullptr) return;

        CommandID receivedCmd;

        while (true) {
            if (xQueueReceive(_cmdQueue, &receivedCmd, portMAX_DELAY) == pdPASS) {

                // RAII Scoped Block for Logging
                {
                    Sentinel::LockGuard lock(g_logLogger);
                    printf("[CmdHandler] EXECUTION: Received Command ID %d\n", (int)receivedCmd);

                    if (receivedCmd == CommandID::RESET_SENSORS) {
                        printf("[CmdHandler] Reseting sensor offsets...\n");
                    }

                    if (receivedCmd == CommandID::SIMULATE_ERROR) {
                        printf("[CmdHandler] CRITICAL: Simulating heavy CPU load...\n");
                        // Note: We simulate load OUTSIDE the lock to allow others to log
                    }
                }

                // Simulate load (Moved outside the lock so we don't block the Watchdog)
                if (receivedCmd == CommandID::SIMULATE_ERROR) {
                    TickType_t startTick = xTaskGetTickCount();
                    while (xTaskGetTickCount() - startTick < pdMS_TO_TICKS(3000)) {}

                    Sentinel::LockGuard lock(g_logLogger);
                    printf("[CmdHandler] Heavy load finished.\n");
                }
            }
        }
    }

    bool CommandHandlerTask::sendCommand(CommandID cmd) {
        if (_cmdQueue == nullptr) return false;
        return xQueueSend(_cmdQueue, &cmd, 0) == pdPASS;
    }
}