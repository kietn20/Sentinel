#pragma once

namespace Sentinel {
    enum class CommandID {
        NONE = 0,
        RESET_SENSORS = 1,
        TOGGLE_LOGGING = 2,
        SIMULATE_ERROR = 3
    };
}