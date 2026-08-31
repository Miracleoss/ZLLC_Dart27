#ifndef USER_COMMON_IMU_DATA_H
#define USER_COMMON_IMU_DATA_H

#include <stdint.h>

/**
 * @brief IMU 数据
 *
 * 封装 BMI088 惯性测量单元的输出数据，供姿态估计使用。
 */
struct ImuData {
    /**
     * BMI088 加速度计在机体坐标系下的比力测量值（单位 m/s^2），
     * 已做过标定并经过确认的传感器-机体坐标变换。
     * 注意：这些值并非直接的平移线加速度。
     */
    float specific_force_x_mps2;  ///< X 轴比力（m/s^2）
    float specific_force_y_mps2;  ///< Y 轴比力（m/s^2）
    float specific_force_z_mps2;  ///< Z 轴比力（m/s^2）

    float gyro_x_radps;  ///< X 轴角速度（rad/s）
    float gyro_y_radps;  ///< Y 轴角速度（rad/s）
    float gyro_z_radps;  ///< Z 轴角速度（rad/s）

    float temperature_deg_c;  ///< 温度（°C）

    uint32_t sample_timestamp_ms;  ///< 采样时间戳（ms）
    uint32_t data_ready_seq;       ///< 数据就绪序列号（递增计数）

    bool valid;  ///< 数据有效性标志

    ImuData()
        : specific_force_x_mps2(0.0f),
          specific_force_y_mps2(0.0f),
          specific_force_z_mps2(0.0f),
          gyro_x_radps(0.0f),
          gyro_y_radps(0.0f),
          gyro_z_radps(0.0f),
          temperature_deg_c(0.0f),
          sample_timestamp_ms(0U),
          data_ready_seq(0U),
          valid(false)
    {
    }
};

#endif /* USER_COMMON_IMU_DATA_H */
