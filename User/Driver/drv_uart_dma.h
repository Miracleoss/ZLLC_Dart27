#ifndef USER_DRIVER_DRV_UART_DMA_H
#define USER_DRIVER_DRV_UART_DMA_H

#include <stdint.h>

#include "Common/common_types.h"
#include "stm32f4xx_hal.h"

class Class_UartDma {
public:
    Class_UartDma();

    ResultCode Bind(UART_HandleTypeDef* uart);
    bool IsBound() const;

    ResultCode StartReceiveToIdle(uint8_t* buffer, uint16_t capacity);
    ResultCode SendAsync(uint8_t* data, uint16_t length);
    void OnRxEventIsr(uint16_t received_length);
    bool TakeRxEvent(uint16_t& received_length);

private:
    ResultCode MapHalStatus(HAL_StatusTypeDef status) const;

    UART_HandleTypeDef* uart_;
    uint8_t* rx_buffer_;
    uint16_t rx_capacity_;
    volatile bool rx_event_pending_;
    volatile uint16_t rx_received_length_;
};

#endif /* USER_DRIVER_DRV_UART_DMA_H */
