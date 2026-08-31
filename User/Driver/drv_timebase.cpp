#include "Driver/drv_timebase.h"

Class_Timebase::Class_Timebase()
    : timer_(nullptr),
      uptime_ms_(0U)
{
}

ResultCode Class_Timebase::Bind(TIM_HandleTypeDef* timer)
{
    if (timer == nullptr) {
        return ResultCode::ConfigError;
    }

    timer_ = timer;
    uptime_ms_ = 0U;
    return ResultCode::Ok;
}

bool Class_Timebase::IsBound() const
{
    return timer_ != nullptr;
}

ResultCode Class_Timebase::Start()
{
    if (!IsBound()) {
        return ResultCode::ConfigError;
    }

    return MapHalStatus(HAL_TIM_Base_Start_IT(timer_));
}

ResultCode Class_Timebase::Stop()
{
    if (!IsBound()) {
        return ResultCode::ConfigError;
    }

    return MapHalStatus(HAL_TIM_Base_Stop_IT(timer_));
}

void Class_Timebase::OnTickIsr()
{
    ++uptime_ms_;
}

uint32_t Class_Timebase::NowMs() const
{
    return uptime_ms_;
}

ResultCode Class_Timebase::MapHalStatus(HAL_StatusTypeDef status) const
{
    switch (status) {
    case HAL_OK:
        return ResultCode::Ok;
    case HAL_TIMEOUT:
        return ResultCode::Timeout;
    case HAL_BUSY:
        return ResultCode::NotReady;
    case HAL_ERROR:
    default:
        return ResultCode::HardwareError;
    }
}
