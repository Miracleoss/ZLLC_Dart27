#ifndef USER_DEVICE_DEV_BMI088_H
#define USER_DEVICE_DEV_BMI088_H

#include "Common/common_types.h"
#include "Driver/drv_gpio_pin.h"
#include "Driver/drv_spi_bus.h"

class Class_Bmi088 {
public:
    Class_Bmi088();

    ResultCode Bind(Class_SpiBus* spi_bus, Class_GpioPin* acc_cs, Class_GpioPin* gyro_cs);
    bool IsBound() const;

private:
    Class_SpiBus* spi_bus_;
    Class_GpioPin* acc_cs_;
    Class_GpioPin* gyro_cs_;
};

#endif /* USER_DEVICE_DEV_BMI088_H */
