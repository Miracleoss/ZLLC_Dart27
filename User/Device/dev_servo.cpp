#include "Device/dev_servo.h"

Class_Servo::Class_Servo()
    : pwm_(nullptr),
      config_(nullptr)
{
}

ResultCode Class_Servo::Bind(Class_PwmChannel* pwm, const ServoConfig* config)
{
    if (pwm == nullptr || config == nullptr) {
        return ResultCode::ConfigError;
    }

    pwm_ = pwm;
    config_ = config;
    return ResultCode::Ok;
}

bool Class_Servo::IsBound() const
{
    return pwm_ != nullptr && config_ != nullptr;
}
