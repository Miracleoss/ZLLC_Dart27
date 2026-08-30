#ifndef USER_COMMON_IMU_DATA_H
#define USER_COMMON_IMU_DATA_H

#include <stdint.h>

struct ImuData {
    /*
     * BMI088 accelerometer specific-force measurements in the body frame,
     * after calibration and the confirmed sensor-to-body transform.
     * These values are not direct translational linear acceleration.
     */
    float specific_force_x_mps2;
    float specific_force_y_mps2;
    float specific_force_z_mps2;

    float gyro_x_radps;
    float gyro_y_radps;
    float gyro_z_radps;

    float temperature_deg_c;

    uint32_t sample_timestamp_ms;
    uint32_t data_ready_seq;

    bool valid;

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
