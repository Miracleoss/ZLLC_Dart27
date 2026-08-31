#include "task_bridge.h"

#include "main.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"

#include "Application/app_dart_system.h"
#include "Common/common_types.h"
#include "Driver/drv_gpio_pin.h"
#include "Driver/drv_pwm_channel.h"
#include "Driver/drv_spi_bus.h"
#include "Driver/drv_timebase.h"
#include "Driver/drv_uart_dma.h"

static Class_SpiBus bmi088_spi;
static Class_GpioPin bmi088_acc_cs;
static Class_GpioPin bmi088_gyro_cs;
static Class_PwmChannel tim1_pwm_ch1;
static Class_PwmChannel tim1_pwm_ch2;
static Class_PwmChannel tim1_pwm_ch3;
static Class_PwmChannel tim1_pwm_ch4;
static Class_PwmChannel imu_heater_pwm;
static Class_UartDma host_uart;
static Class_Timebase system_timebase;
static Class_DartSystem dart_system;

static ResultCode task_init_result = ResultCode::Ok;

static void StoreFirstTaskInitError(ResultCode result)
{
    if (task_init_result == ResultCode::Ok && result != ResultCode::Ok) {
        task_init_result = result;
    }
}

/**
 * @brief 飞控任务初始化
 *
 * 完成各驱动、传感器、舵机及控制算法的初始化。
 */
void Task_Init(void)
{
    task_init_result = ResultCode::Ok;

    StoreFirstTaskInitError(bmi088_spi.Bind(&hspi1));
    StoreFirstTaskInitError(bmi088_acc_cs.Bind(BMI088_ACC_CS_GPIO_Port, BMI088_ACC_CS_Pin));
    StoreFirstTaskInitError(bmi088_gyro_cs.Bind(BMI088_GYRO_CS_GPIO_Port, BMI088_GYRO_CS_Pin));

    StoreFirstTaskInitError(tim1_pwm_ch1.Bind(&htim1, TIM_CHANNEL_1, 1000000U));
    StoreFirstTaskInitError(tim1_pwm_ch2.Bind(&htim1, TIM_CHANNEL_2, 1000000U));
    StoreFirstTaskInitError(tim1_pwm_ch3.Bind(&htim1, TIM_CHANNEL_3, 1000000U));
    StoreFirstTaskInitError(tim1_pwm_ch4.Bind(&htim1, TIM_CHANNEL_4, 1000000U));
    StoreFirstTaskInitError(imu_heater_pwm.Bind(&htim3, TIM_CHANNEL_3, 84000000U));

    StoreFirstTaskInitError(host_uart.Bind(&huart1));
    StoreFirstTaskInitError(system_timebase.Bind(&htim5));

    if (task_init_result == ResultCode::Ok) {
        StoreFirstTaskInitError(dart_system.BindBmi088(&bmi088_spi, &bmi088_acc_cs, &bmi088_gyro_cs));
        StoreFirstTaskInitError(dart_system.BindImuHeater(&imu_heater_pwm));
    }
}

/**
 * @brief 飞控任务主循环
 *
 * 由主程序周期调用，执行传感器数据读取、姿态估计、控制解算与舵机输出。
 */
void Task_Loop(void)
{
}
