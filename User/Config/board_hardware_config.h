#ifndef USER_CONFIG_BOARD_HARDWARE_CONFIG_H
#define USER_CONFIG_BOARD_HARDWARE_CONFIG_H

enum class PwmChannelId {
    Unassigned,
    Tim1Ch1,
    Tim1Ch2,
    Tim1Ch3,
    Tim1Ch4,
    Tim3Ch3
};

enum class SpiBusId {
    Spi1
};

enum class UartPortId {
    Usart1
};

enum class TimerId {
    Tim5
};

inline bool IsServoPwmChannel(PwmChannelId pwm_channel_id)
{
    return pwm_channel_id == PwmChannelId::Tim1Ch1 ||
           pwm_channel_id == PwmChannelId::Tim1Ch2 ||
           pwm_channel_id == PwmChannelId::Tim1Ch3 ||
           pwm_channel_id == PwmChannelId::Tim1Ch4;
}

inline PwmChannelId GetHeaterPwmChannelId()
{
    return PwmChannelId::Tim3Ch3;
}

inline SpiBusId GetBmi088SpiBusId()
{
    return SpiBusId::Spi1;
}

inline UartPortId GetA133pUartPortId()
{
    return UartPortId::Usart1;
}

inline TimerId GetSchedulerTimerId()
{
    return TimerId::Tim5;
}

#endif /* USER_CONFIG_BOARD_HARDWARE_CONFIG_H */
