#include <iostream>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Task.hpp"
#include "TelemetryTask.hpp"

// Global Mutex handle
SemaphoreHandle_t g_logMutex = nullptr;

// --- The Assert Handler ---
extern "C" void vAssertCalled(unsigned long ulLine, const char* const pcFileName)
{
    printf("ASSERT FAILED! File: %s, Line: %lu\n", pcFileName, ulLine);

    // Break into the debugger if attached
    __debugbreak();

    // Hang here
    for (;;);
}

// --- Required Hook Functions ---
// FreeRTOS expects these if certain features are enabled.
extern "C" void vApplicationStackOverflowHook(TaskHandle_t xTask, char* pcTaskName)
{
    printf("STACK OVERFLOW in task: %s\n", pcTaskName);
    __debugbreak();
    for (;;);
}

// --- Updated Heartbeat Task ---
class HeartbeatTask : public Sentinel::TaskBase {
public:
    HeartbeatTask() : TaskBase("Heartbeat", 1024, 1) {}

    void run() override {
        while (true) {
            // Use the Mutex before printing
            if (xSemaphoreTake(g_logMutex, portMAX_DELAY) == pdPASS) {
                printf("[System] Heartbeat: Satellite is operational.\n");
                xSemaphoreGive(g_logMutex);
            }
            vTaskDelay(pdMS_TO_TICKS(1000));
        }
    }
};

int main() {
    // 1. Create the Mutex before any tasks start!
    g_logMutex = xSemaphoreCreateMutex();

    if (g_logMutex == nullptr) {
        printf("Failed to create Mutex!\n");
        return -1;
    }

    printf("--- Sentinel Flight Software Starting ---\n");

    // 2. Instantiate tasks
    static HeartbeatTask heartbeat;
    static Sentinel::TelemetryTask telemetry;

    // 3. Start tasks
    heartbeat.start();
    telemetry.start();

    // 4. Start Scheduler
    vTaskStartScheduler();

    for (;;);
    return 0;
}