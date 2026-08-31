#include "Config/servo_config.h"

/**
 * @brief 舵机配置表
 *
 * 各字段依次为：舵面标识、PWM 通道标识、刷新频率、死区、是否反向、
 * 中立位脉宽、微调脉宽、物理最小/最大脉宽、飞行最小/最大偏转量、
 * 弧度-脉宽换算系数、是否已标定。
 *
 * 注意：逻辑-物理 PWM 映射、飞行偏转限位、换算、反向与微调等参数
 *       需在整机装配后进行台架标定后填入。
 */
const ServoConfig kServoConfigs[kSurfaceCount] = {
    {
        SurfaceId::Servo1RightUpper, ///< 舵面标识
        PwmChannelId::Unassigned,     ///< PWM 通道（待分配）
        333U,                         ///< 刷新频率 333Hz
        2U,                           ///< 死区 2us
        false,                        ///< 不反向
        1500U,                        ///< 中立位脉宽 1500us
        0,                            ///< 微调 0
        500U,                         ///< 物理最小脉宽 500us
        2500U,                        ///< 物理最大脉宽 2500us
        0.0f,                         ///< 飞行最小偏转（待标定）
        0.0f,                         ///< 飞行最大偏转（待标定）
        0.0f,                         ///< 弧度-脉宽换算系数（待标定）
        false                         ///< 未标定
    },
    {
        SurfaceId::Servo2LeftUpper,
        PwmChannelId::Unassigned,
        333U,
        2U,
        false,
        1500U,
        0,
        500U,
        2500U,
        0.0f,
        0.0f,
        0.0f,
        false
    },
    {
        SurfaceId::Servo3LeftLower,
        PwmChannelId::Unassigned,
        333U,
        2U,
        false,
        1500U,
        0,
        500U,
        2500U,
        0.0f,
        0.0f,
        0.0f,
        false
    },
    {
        SurfaceId::Servo4RightLower,
        PwmChannelId::Unassigned,
        333U,
        2U,
        false,
        1500U,
        0,
        500U,
        2500U,
        0.0f,
        0.0f,
        0.0f,
        false
    }
};
