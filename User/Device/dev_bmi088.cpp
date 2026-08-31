#include "Device/dev_bmi088.h"

Class_Bmi088::Class_Bmi088()
    : spi_bus_(nullptr),
      acc_cs_(nullptr),
      gyro_cs_(nullptr)
{
}

ResultCode Class_Bmi088::Bind(Class_SpiBus* spi_bus, Class_GpioPin* acc_cs, Class_GpioPin* gyro_cs)
{
    if (spi_bus == nullptr || acc_cs == nullptr || gyro_cs == nullptr) {
        return ResultCode::ConfigError;
    }

    spi_bus_ = spi_bus;
    acc_cs_ = acc_cs;
    gyro_cs_ = gyro_cs;
    return ResultCode::Ok;
}

bool Class_Bmi088::IsBound() const
{
    return spi_bus_ != nullptr && acc_cs_ != nullptr && gyro_cs_ != nullptr;
}
