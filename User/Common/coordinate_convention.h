#ifndef USER_COMMON_COORDINATE_CONVENTION_H
#define USER_COMMON_COORDINATE_CONVENTION_H

/**
 * @brief 坐标系约定
 *
 * 机体坐标系（从镖体尾部看向镖头方向）：
 *   +X：前向，+Y：右向，+Z：下向（右手系）。
 * 正的滚转、俯仰、偏航分别绕 +X、+Y、+Z 轴旋转。
 *
 * 舵面布局：
 *   Servo2 左上       Servo1 右上
 *   Servo3 左下       Servo4 右下
 *
 * 注：舵机正反方向以及 BMI088 传感器到机体的坐标变换并未在此处固化，
 *     需在整机标定后另行确定。
 */
enum class BodyAxis {
    X, ///< 机体 X 轴（前向）
    Y, ///< 机体 Y 轴（右向）
    Z  ///< 机体 Z 轴（下向）
};

#endif /* USER_COMMON_COORDINATE_CONVENTION_H */
