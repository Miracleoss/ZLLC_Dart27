#ifndef USER_CONFIG_SERVO_CONFIG_H
#define USER_CONFIG_SERVO_CONFIG_H

#include <stdint.h>

#include "Common/common_types.h"
#include "Config/board_hardware_config.h"

struct ServoConfig {
    SurfaceId surface_id;
    PwmChannelId pwm_channel_id;

    uint16_t refresh_rate_hz;
    uint16_t deadband_us;

    bool reversed;

    uint16_t neutral_pulse_us;
    int16_t trim_pulse_us;

    uint16_t physical_min_pulse_us;
    uint16_t physical_max_pulse_us;

    float flight_min_deflection_rad;
    float flight_max_deflection_rad;
    float rad_to_pulse_width_us;

    bool calibrated;
};

extern const ServoConfig kServoConfigs[kSurfaceCount];

#endif /* USER_CONFIG_SERVO_CONFIG_H */
