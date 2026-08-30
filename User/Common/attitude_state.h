#ifndef USER_COMMON_ATTITUDE_STATE_H
#define USER_COMMON_ATTITUDE_STATE_H

#include <stdint.h>

struct AttitudeState {
    float roll_rad;
    float pitch_rad;
    float yaw_rad;

    float roll_rate_radps;
    float pitch_rate_radps;
    float yaw_rate_radps;

    uint32_t timestamp_ms;

    bool valid;

    AttitudeState()
        : roll_rad(0.0f),
          pitch_rad(0.0f),
          yaw_rad(0.0f),
          roll_rate_radps(0.0f),
          pitch_rate_radps(0.0f),
          yaw_rate_radps(0.0f),
          timestamp_ms(0U),
          valid(false)
    {
    }
};

#endif /* USER_COMMON_ATTITUDE_STATE_H */
