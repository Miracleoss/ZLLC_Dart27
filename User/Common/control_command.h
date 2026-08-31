#ifndef USER_COMMON_CONTROL_COMMAND_H
#define USER_COMMON_CONTROL_COMMAND_H

#include <stdint.h>

/**
 * @brief 机体控制指令
 *
 * 由上层控制算法输出的、以等效控制面偏转（弧度）表示的机体三轴控制请求，
 * 后续交由 X 尾翼混控器（XTailMixer）换算为各舵面实际偏转量。
 */
struct BodyControlCommand {
    float roll_equiv_rad;   ///< 滚转等效控制面偏转（rad）
    float pitch_equiv_rad;  ///< 俯仰等效控制面偏转（rad）
    float yaw_equiv_rad;    ///< 偏航等效控制面偏转（rad）

    uint32_t timestamp_ms;  ///< 时间戳（ms）

    bool valid;             ///< 指令有效性标志

    BodyControlCommand()
        : roll_equiv_rad(0.0f),
          pitch_equiv_rad(0.0f),
          yaw_equiv_rad(0.0f),
          timestamp_ms(0U),
          valid(false)
    {
    }
};

#endif /* USER_COMMON_CONTROL_COMMAND_H */
