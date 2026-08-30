#ifndef USER_COMMON_SYSTEM_STATUS_H
#define USER_COMMON_SYSTEM_STATUS_H

#include <stdint.h>

#include "Common/common_types.h"

struct SystemStatus {
    FlightMode mode;

    bool imu_ready;
    bool heater_ready;
    bool host_alive;
    bool servo_ready;

    FaultFlags fault_flags;
    ResultCode last_error;

    uint32_t uptime_ms;
    uint32_t overrun_count;

    SystemStatus()
        : mode(FlightMode::Init),
          imu_ready(false),
          heater_ready(false),
          host_alive(false),
          servo_ready(false),
          fault_flags(0U),
          last_error(ResultCode::Ok),
          uptime_ms(0U),
          overrun_count(0U)
    {
    }
};

#endif /* USER_COMMON_SYSTEM_STATUS_H */
