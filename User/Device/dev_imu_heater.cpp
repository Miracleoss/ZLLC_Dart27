#include "Device/dev_imu_heater.h"

Class_ImuHeater::Class_ImuHeater()
    : pwm_(nullptr)
{
}

ResultCode Class_ImuHeater::Bind(Class_PwmChannel* pwm)
{
    if (pwm == nullptr) {
        return ResultCode::ConfigError;
    }

    pwm_ = pwm;
    return ResultCode::Ok;
}

bool Class_ImuHeater::IsBound() const
{
    return pwm_ != nullptr;
}
