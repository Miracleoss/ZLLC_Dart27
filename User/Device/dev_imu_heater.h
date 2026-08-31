#ifndef USER_DEVICE_DEV_IMU_HEATER_H
#define USER_DEVICE_DEV_IMU_HEATER_H

#include "Common/common_types.h"
#include "Driver/drv_pwm_channel.h"

class Class_ImuHeater {
public:
    Class_ImuHeater();

    ResultCode Bind(Class_PwmChannel* pwm);
    bool IsBound() const;

private:
    Class_PwmChannel* pwm_;
};

#endif /* USER_DEVICE_DEV_IMU_HEATER_H */
