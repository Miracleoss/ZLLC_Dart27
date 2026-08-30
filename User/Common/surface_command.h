#ifndef USER_COMMON_SURFACE_COMMAND_H
#define USER_COMMON_SURFACE_COMMAND_H

#include <stdint.h>

#include "Common/common_types.h"

inline bool TryGetSurfaceIndex(SurfaceId surface_id, uint32_t& surface_index)
{
    switch (surface_id) {
    case SurfaceId::Servo1RightUpper:
        surface_index = 0U;
        return true;
    case SurfaceId::Servo2LeftUpper:
        surface_index = 1U;
        return true;
    case SurfaceId::Servo3LeftLower:
        surface_index = 2U;
        return true;
    case SurfaceId::Servo4RightLower:
        surface_index = 3U;
        return true;
    default:
        surface_index = 0U;
        return false;
    }
}

inline bool TryGetSurfaceId(uint32_t surface_index, SurfaceId& surface_id)
{
    switch (surface_index) {
    case 0U:
        surface_id = SurfaceId::Servo1RightUpper;
        return true;
    case 1U:
        surface_id = SurfaceId::Servo2LeftUpper;
        return true;
    case 2U:
        surface_id = SurfaceId::Servo3LeftLower;
        return true;
    case 3U:
        surface_id = SurfaceId::Servo4RightLower;
        return true;
    default:
        surface_id = SurfaceId::Servo1RightUpper;
        return false;
    }
}

/* Index order is Servo1 right upper, Servo2 left upper, Servo3 left lower,
 * and Servo4 right lower. Deflections are in radians. */
struct SurfaceCommand {
    float surface_deflection_rad[kSurfaceCount];

    uint32_t timestamp_ms;

    bool valid;

    SurfaceCommand()
        : timestamp_ms(0U),
          valid(false)
    {
        surface_deflection_rad[0] = 0.0f;
        surface_deflection_rad[1] = 0.0f;
        surface_deflection_rad[2] = 0.0f;
        surface_deflection_rad[3] = 0.0f;
    }
};

#endif /* USER_COMMON_SURFACE_COMMAND_H */
