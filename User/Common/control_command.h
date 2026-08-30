#ifndef USER_COMMON_CONTROL_COMMAND_H
#define USER_COMMON_CONTROL_COMMAND_H

#include <stdint.h>

/* Equivalent control-surface requests for XTailMixer, in radians. */
struct BodyControlCommand {
    float roll_equiv_rad;
    float pitch_equiv_rad;
    float yaw_equiv_rad;

    uint32_t timestamp_ms;

    bool valid;

    BodyControlCommand()
        : roll_equiv_rad(0.0f),
          pitch_equiv_rad(0.0f),
          yaw_equiv_rad(0.0f),
          timestamp_ms(0U),
          valid(false)
    {
    }
};

#endif /* USER_COMMON_CONTROL_COMMAND_H */
