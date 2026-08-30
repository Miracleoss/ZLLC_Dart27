#ifndef USER_COMMON_COMMON_TYPES_H
#define USER_COMMON_COMMON_TYPES_H

#include <stdint.h>

enum class ResultCode {
    Ok,
    NotReady,
    Timeout,
    InvalidData,
    HardwareError,
    ConfigError
};

enum class FlightMode {
    Init,
    Ready,
    Active,
    Failsafe
};

enum class SurfaceId {
    Servo1RightUpper,
    Servo2LeftUpper,
    Servo3LeftLower,
    Servo4RightLower
};

static const uint32_t kSurfaceCount = 4U;

enum class FaultCode : uint32_t {
    None = 0U,
    ImuInit = 1UL << 0,
    ImuStale = 1UL << 1,
    HostTimeout = 1UL << 2,
    InvalidHostData = 1UL << 3,
    ControllerInvalid = 1UL << 4,
    TaskOverrun = 1UL << 5
};

typedef uint32_t FaultFlags;

inline FaultFlags FaultMask(FaultCode fault_code)
{
    return static_cast<FaultFlags>(fault_code);
}

inline bool HasFault(FaultFlags fault_flags, FaultCode fault_code)
{
    return (fault_flags & FaultMask(fault_code)) != 0U;
}

#endif /* USER_COMMON_COMMON_TYPES_H */
