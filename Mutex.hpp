#pragma once
#include "FreeRTOS.h"
#include "semphr.h"

namespace Sentinel {

    // A wrapper around the raw FreeRTOS Mutex
    class Mutex {
    public:
        Mutex() {
            _handle = xSemaphoreCreateMutex();
        }

        ~Mutex() {
            if (_handle) {
                vSemaphoreDelete(_handle);
            }
        }

        // "delete" the ability to copy this object
        // can't have two objects owning the same Mutex handle easily
        Mutex(const Mutex&) = delete;
        Mutex& operator=(const Mutex&) = delete;

        SemaphoreHandle_t getHandle() const { return _handle; }

    private:
        SemaphoreHandle_t _handle;
    };

    // The RAII "Librarian"
    class LockGuard {
    public:
        // Constructor: Takes the Mutex (Locks it)
        explicit LockGuard(Mutex& mutex) : _mutex(mutex) {
            xSemaphoreTake(_mutex.getHandle(), portMAX_DELAY);
        }

        // Destructor: Automatically called when the variable goes out of scope (Gives it)
        ~LockGuard() {
            xSemaphoreGive(_mutex.getHandle());
        }

        // Prevent copying
        LockGuard(const LockGuard&) = delete;
        LockGuard& operator=(const LockGuard&) = delete;

    private:
        Mutex& _mutex;
    };
}