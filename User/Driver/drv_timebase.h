#ifndef USER_DRIVER_DRV_TIMEBASE_H
#define USER_DRIVER_DRV_TIMEBASE_H

#include <stdint.h>

#include "Common/common_types.h"
#include "stm32f4xx_hal.h"

/**
 * @brief 时基封装类
 *
 * 基于定时器中断维护一个毫秒级运行时间计数，为系统提供统一的时间基准。
 */
class Class_Timebase {
public:
    Class_Timebase();

    /// 绑定定时器
    ResultCode Bind(TIM_HandleTypeDef* timer);

    /// 查询是否已绑定
    bool IsBound() const;

    /// 启动时基（定时器中断）
    ResultCode Start();

    /// 停止时基
    ResultCode Stop();

    /// 定时器中断服务函数（每毫秒调用一次，累加计数）
    void OnTickIsr();

    /// 获取当前运行时间（ms）
    uint32_t NowMs() const;

private:
    /// 将 HAL 状态码转换为 ResultCode
    ResultCode MapHalStatus(HAL_StatusTypeDef status) const;

    TIM_HandleTypeDef* timer_;         ///< 定时器句柄指针
    volatile uint32_t uptime_ms_;      ///< 运行时间计数（ms），volatile 修饰以在中断中安全访问
};

#endif /* USER_DRIVER_DRV_TIMEBASE_H */
