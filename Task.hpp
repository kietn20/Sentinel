#pragma once
#include "FreeRTOS.h"
#include "task.h"
#include <string>

namespace Sentinel {

    class TaskBase {
    public:
        TaskBase(std::string name, uint16_t stackSize, UBaseType_t priority);
        virtual ~TaskBase() = default;

        // Starts the task in the FreeRTOS scheduler
        void start();

        // The actual logic our satellite tasks will implement
        virtual void run() = 0;

    protected:
        TaskHandle_t _handle = nullptr;
        std::string _name;
        uint16_t _stackSize;
        UBaseType_t _priority;

    private:
        // The "Trampoline": This is the static function FreeRTOS will call
        static void taskTrampoline(void* pvParameters);
    };

}