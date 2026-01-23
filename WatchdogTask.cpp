#include "WatchdogTask.hpp"
#include "semphr.h"
#include <iostream>

extern SemaphoreHandle_t g_logMutex;

namespace Sentinel {
    void WatchdogTask::run() {
        TickType_t xLastWakeTime = xTaskGetTickCount();
        const TickType_t xFrequency = pdMS_TO_TICKS(100); // Runs every 100ms

        while (true) {
            vTaskDelayUntil(&xLastWakeTime, xFrequency);

            // The Watchdog needs the Log Mutex to report status
            if (xSemaphoreTake(g_logMutex, pdMS_TO_TICKS(50)) == pdPASS) {
                printf("[WATCHDOG] System Health OK. Heartbeat within limits.\n");
                xSemaphoreGive(g_logMutex);
            }
            else {
                // If the watchdog can't get the mutex within 50ms, something is wrong!
                printf("[!!!] WATCHDOG WARNING: System Latency Detected!\n");
            }
        }
    }
}