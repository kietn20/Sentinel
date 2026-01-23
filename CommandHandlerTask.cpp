#include "CommandHandlerTask.hpp"
#include "semphr.h"
#include <iostream>

extern SemaphoreHandle_t g_logMutex;

namespace Sentinel {

    void CommandHandlerTask::run() {
        // 1. Create a queue that can hold 10 CommandID items
        _cmdQueue = xQueueCreate(10, sizeof(CommandID));

        if (_cmdQueue == nullptr) {
            return;
        }

        CommandID receivedCmd;

        while (true) {
            // 2. Block and wait for a message in the queue.
            // portMAX_DELAY means "Wait forever until a message arrives."
            if (xQueueReceive(_cmdQueue, &receivedCmd, portMAX_DELAY) == pdPASS) {

                // 3. Process the command
                if (xSemaphoreTake(g_logMutex, portMAX_DELAY) == pdPASS) {
                    printf("[CmdHandler] EXECUTION: Received Command ID %d\n", (int)receivedCmd);

                    if (receivedCmd == CommandID::RESET_SENSORS) {
                        printf("[CmdHandler] Reseting sensor offsets...\n");
                    }

                    xSemaphoreGive(g_logMutex);
                }
            }
        }
    }

    bool CommandHandlerTask::sendCommand(CommandID cmd) {
        if (_cmdQueue == nullptr) return false;

        // 4. Send the command to the back of the queue.
        // We wait 0 ticks because we don't want the sender to block.
        return xQueueSend(_cmdQueue, &cmd, 0) == pdPASS;
    }
}