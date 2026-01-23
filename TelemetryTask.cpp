#include "TelemetryTask.hpp"
#include <iostream>
#include "semphr.h"

// Defined this global Mutex in main.cpp
extern SemaphoreHandle_t g_logMutex;

namespace Sentinel {

    void TelemetryTask::run() {
        // TickType_t stores the internal RTOS clock count
        TickType_t xLastWakeTime = xTaskGetTickCount();
        const TickType_t xFrequency = pdMS_TO_TICKS(500); // 500ms period

        float simulatedTemp = 25.0f;

        while (true) {
            // vTaskDelayUntil ensures the period remains constant even 
            // if the work inside the loop takes time.
            vTaskDelayUntil(&xLastWakeTime, xFrequency);

            // Simulate reading a sensor
            simulatedTemp += 0.1f;
            if (simulatedTemp > 30.0f) simulatedTemp = 25.0f;

            // PROTECTED LOGGING
            if (xSemaphoreTake(g_logMutex, portMAX_DELAY) == pdPASS) {
                printf("[Telemetry] Sensor Temp: %.2f C\n", simulatedTemp);
                xSemaphoreGive(g_logMutex);
            }
        }
    }
}