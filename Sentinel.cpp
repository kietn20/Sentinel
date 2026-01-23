#include <iostream>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "Task.hpp"
#include "TelemetryTask.hpp"
#include "CommandHandlerTask.hpp"
#include "WatchdogTask.hpp"

// Global Mutex handle
SemaphoreHandle_t g_logMutex = nullptr;

static Sentinel::CommandHandlerTask cmdHandler;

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



class HeartbeatTask : public Sentinel::TaskBase {
public:
    HeartbeatTask(Sentinel::CommandHandlerTask& handler)
        : TaskBase("Heartbeat", 1024, 1), _handler(handler) {}

    void run() override {
        int count = 0;
        while (true) {
            if (xSemaphoreTake(g_logMutex, portMAX_DELAY) == pdPASS) {
                printf("[System] Heartbeat: Satellite is operational.\n");
                xSemaphoreGive(g_logMutex);
            }

            // Every 5 heartbeats, simulate a command from Earth
            count++;
            if (count >= 2) { // Every 10 seconds
                _handler.sendCommand(Sentinel::CommandID::SIMULATE_ERROR);
                count = 0;
            }

            vTaskDelay(pdMS_TO_TICKS(500)); // Check every 500ms
        }
    }
private:
    Sentinel::CommandHandlerTask& _handler;
};



int main() {
    // 1. Create the Mutex before any tasks start!
    g_logMutex = xSemaphoreCreateMutex();


    //g_logMutex = xSemaphoreCreateBinary();
    //xSemaphoreGive(g_logMutex);


    if (g_logMutex == nullptr) {
        printf("Failed to create Mutex!\n");
        return -1;
    }

    printf("--- Sentinel Flight Software Starting ---\n");

    // 2. Instantiate tasks
    static Sentinel::CommandHandlerTask cmdHandler;
    static HeartbeatTask heartbeat(cmdHandler); // Pass handler to heartbeat
    static Sentinel::TelemetryTask telemetry;
    static Sentinel::WatchdogTask watchdog;

    // 3. Start tasks
    cmdHandler.start();
    heartbeat.start();
    telemetry.start();
    watchdog.start();


    // 4. Start Scheduler
    vTaskStartScheduler();

    return 0;
}