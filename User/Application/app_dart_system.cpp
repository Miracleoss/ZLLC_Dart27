#include "Application/app_dart_system.h"

Class_DartSystem::Class_DartSystem()
    : bmi088_(),
      servos_(),
      imu_heater_(),
      xtail_mixer_(),
      attitude_estimator_(),
      system_status_()
{
}

ResultCode Class_DartSystem::BindBmi088(Class_SpiBus* spi_bus, Class_GpioPin* acc_cs, Class_GpioPin* gyro_cs)
{
    const ResultCode result = bmi088_.Bind(spi_bus, acc_cs, gyro_cs);
    StoreLastError(result);
    return result;
}

ResultCode Class_DartSystem::BindImuHeater(Class_PwmChannel* heater_pwm)
{
    const ResultCode result = imu_heater_.Bind(heater_pwm);
    StoreLastError(result);
    return result;
}

bool Class_DartSystem::IsBmi088Bound() const
{
    return bmi088_.IsBound();
}

bool Class_DartSystem::IsImuHeaterBound() const
{
    return imu_heater_.IsBound();
}

bool Class_DartSystem::IsServoBound(uint32_t index) const
{
    if (index >= kSurfaceCount) {
        return false;
    }

    return servos_[index].IsBound();
}

void Class_DartSystem::StoreLastError(ResultCode result)
{
    system_status_.last_error = result;
}
