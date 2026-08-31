#ifndef USER_APPLICATION_APP_DART_SYSTEM_H
#define USER_APPLICATION_APP_DART_SYSTEM_H

#include <stdint.h>

#include "Algorithm/alg_attitude_estimator.h"
#include "Algorithm/alg_xtail_mixer.h"
#include "Common/common_types.h"
#include "Common/system_status.h"
#include "Device/dev_bmi088.h"
#include "Device/dev_imu_heater.h"
#include "Device/dev_servo.h"

class Class_GpioPin;
class Class_PwmChannel;
class Class_SpiBus;

/**
 * @brief 飞控系统顶层聚合类
 *
 * 作为整机飞控系统的顶层容器，聚合并协调以下模块：
 *   - BMI088 惯性传感器（SPI 总线 + 双片选）
 *   - 四路舵机（X 尾翼四舵面）
 *   - IMU 加热器（PWM 通道）
 *   - X 尾翼混控算法（机体控制指令 -> 舵面指令）
 *   - 姿态估计算法（IMU 数据 -> 姿态状态）
 *   - 系统状态（SystemStatus）
 *
 * 本类负责各模块的绑定（Bind）与错误记录；具体的传感器读取、姿态解算、
 * 控制解算与舵机输出将在后续任务循环（Task_Loop）中实现。
 */
class Class_DartSystem {
public:
    Class_DartSystem();

    /// 绑定 BMI088 惯性传感器（SPI 总线 + 加速度计/陀螺仪片选引脚）
    ResultCode BindBmi088(Class_SpiBus* spi_bus, Class_GpioPin* acc_cs, Class_GpioPin* gyro_cs);

    /// 绑定 IMU 加热器（PWM 通道）
    ResultCode BindImuHeater(Class_PwmChannel* heater_pwm);

    /// 查询 BMI088 是否已绑定
    bool IsBmi088Bound() const;

    /// 查询 IMU 加热器是否已绑定
    bool IsImuHeaterBound() const;

    /// 查询指定下标的舵机是否已绑定
    bool IsServoBound(uint32_t index) const;

private:
    /// 记录最近一次错误码
    void StoreLastError(ResultCode result);

    Class_Bmi088 bmi088_;                         ///< BMI088 惯性传感器
    Class_Servo servos_[kSurfaceCount];           ///< 四路舵机（对应四个舵面）
    Class_ImuHeater imu_heater_;                  ///< IMU 加热器
    Class_XTailMixer xtail_mixer_;                ///< X 尾翼混控器
    Class_AttitudeEstimator attitude_estimator_;  ///< 姿态估计器
    SystemStatus system_status_;                  ///< 系统状态
};

#endif /* USER_APPLICATION_APP_DART_SYSTEM_H */
