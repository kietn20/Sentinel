#include "TelemetryTask.hpp"
#include "semphr.h"
#include "Mutex.hpp"
#include <iostream>

// Defined this global Mutex in main.cpp
//extern SemaphoreHandle_t g_logMutex; // OLD WAY

extern Sentinel::Mutex g_logLogger; // NEW WAY


namespace Sentinel {

    void TelemetryTask::run() {
        // TickType_t stores the internal RTOS clock count
        TickType_t xLastWakeTime = xTaskGetTickCount();
        const TickType_t xFrequency = pdMS_TO_TICKS(500); // 500ms period

        float simulatedTemp = 25.0f;

        while (true) {
            vTaskDelayUntil(&xLastWakeTime, xFrequency);
            simulatedTemp += 0.1f;

            // NEW RAII STYLE:
            {
                // The LockGuard grabs the mutex here
                Sentinel::LockGuard lock(g_logLogger);

                printf("[Telemetry] Sensor Temp: %.2f C\n", simulatedTemp);

            } // <--- The 'lock' variable dies here, and AUTOMATICALLY releases the mutex
        }
    }
}