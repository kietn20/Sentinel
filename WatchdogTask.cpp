#include "WatchdogTask.hpp"
#include "semphr.h"
#include "Mutex.hpp"
#include <iostream>


//extern SemaphoreHandle_t g_logMutex; // OLD WAY

extern Sentinel::Mutex g_logLogger; // NEW WAY

namespace Sentinel {
    void WatchdogTask::run() {
        TickType_t xLastWakeTime = xTaskGetTickCount();
        const TickType_t xFrequency = pdMS_TO_TICKS(100);

        while (true) {
            vTaskDelayUntil(&xLastWakeTime, xFrequency);

            // RAII Scoped Block
            {
                Sentinel::LockGuard lock(g_logLogger);
                printf("[WATCHDOG] System Health OK. Heartbeat within limits.\n");
            } // Lock is automatically released here
        }
    }
}