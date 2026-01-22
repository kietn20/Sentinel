#include "Task.hpp"

namespace Sentinel {

    TaskBase::TaskBase(std::string name, uint16_t stackSize, UBaseType_t priority)
        : _name(name), _stackSize(stackSize), _priority(priority) {}

    void TaskBase::start() {
        // xTaskCreate is the raw C function. 
        // We pass 'this' so the trampoline knows which object to run.
        xTaskCreate(
            TaskBase::taskTrampoline,
            _name.c_str(),
            _stackSize,
            this,
            _priority,
            &_handle
        );
    }

    void TaskBase::taskTrampoline(void* pvParameters) {
        // Convert the generic void* back into a TaskBase pointer
        TaskBase* taskInstance = static_cast<TaskBase*>(pvParameters);

        if (taskInstance) {
            taskInstance->run();
        }

        // Safety: If run() ever returns, delete the task
        vTaskDelete(nullptr);
    }
}