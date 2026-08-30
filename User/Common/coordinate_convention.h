#ifndef USER_COMMON_COORDINATE_CONVENTION_H
#define USER_COMMON_COORDINATE_CONVENTION_H

/*
 * Body frame, viewed from dart tail toward dart nose:
 *   +X: forward, +Y: right, +Z: down (right-handed).
 * Positive roll, pitch, and yaw rotate around +X, +Y, and +Z.
 *
 * Servo layout:
 *   Servo2 left upper       Servo1 right upper
 *   Servo3 left lower       Servo4 right lower
 *
 * Servo reversal and the BMI088 sensor-to-body transform are not fixed here.
 */
enum class BodyAxis {
    X,
    Y,
    Z
};

#endif /* USER_COMMON_COORDINATE_CONVENTION_H */
