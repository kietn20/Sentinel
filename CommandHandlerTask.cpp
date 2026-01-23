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
                if (receivedCmd == CommandID::SIMULATE_ERROR) {
                    printf("[CmdHandler] CRITICAL: Simulating heavy CPU load (Priority Inversion Trap)...\n");

                    // Simulate a heavy computation that takes 3 seconds 
                    // WITHOUT calling vTaskDelay (hogging the CPU)
                    TickType_t startTick = xTaskGetTickCount();
                    while (xTaskGetTickCount() - startTick < pdMS_TO_TICKS(3000)) {
                        // Busy wait cuz this simulates a task that doesn't "yield" the CPU
                    }
                    printf("[CmdHandler] Heavy load finished.\n");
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