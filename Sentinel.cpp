#include <iostream>
#include "FreeRTOS.h"
#include "task.h"
#include "Task.hpp"

// --- The Assert Handler ---
// This is what the Linker was looking for. 
// In a real satellite, this might trigger a reboot. 
// Here, we just print the error and hang so we can debug.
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

// --- Our First Task ---
class HeartbeatTask : public Sentinel::TaskBase {
public:
    // We call the parent constructor: Name, Stack Size, Priority
    HeartbeatTask() : TaskBase("Heartbeat", 1024, 1) {}

    void run() override {
        while (true) {
            printf("[System] Heartbeat: Satellite is operational.\n");
            
            // RTOS Concept: vTaskDelay blocks the task, letting 
            // the CPU work on other things, for X ticks.
            // pdMS_TO_TICKS(1000) converts 1000ms to system ticks.
            vTaskDelay(pdMS_TO_TICKS(1000)); 
        }
    }
};

int main() {
    printf("--- Sentinel Flight Software Starting ---\n");

    // 1. Instantiate the task
    static HeartbeatTask heartbeat;

    // 2. Register it with the kernel
    heartbeat.start();

    // 3. Start the Scheduler. 
    // This function NEVER returns. The kernel takes control here.
    vTaskStartScheduler();

    // We should never get here
    for (;;);
    return 0;
}