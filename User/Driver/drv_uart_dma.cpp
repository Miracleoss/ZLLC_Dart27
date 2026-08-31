#include "Driver/drv_uart_dma.h"

Class_UartDma::Class_UartDma()
    : uart_(nullptr),
      rx_buffer_(nullptr),
      rx_capacity_(0U),
      rx_event_pending_(false),
      rx_received_length_(0U)
{
}

ResultCode Class_UartDma::Bind(UART_HandleTypeDef* uart)
{
    if (uart == nullptr) {
        return ResultCode::ConfigError;
    }

    uart_ = uart;
    return ResultCode::Ok;
}

bool Class_UartDma::IsBound() const
{
    return uart_ != nullptr;
}

ResultCode Class_UartDma::StartReceiveToIdle(uint8_t* buffer, uint16_t capacity)
{
    if (!IsBound()) {
        return ResultCode::ConfigError;
    }

    if (buffer == nullptr || capacity == 0U) {
        return ResultCode::InvalidData;
    }

    rx_buffer_ = buffer;
    rx_capacity_ = capacity;
    rx_event_pending_ = false;
    rx_received_length_ = 0U;

    return MapHalStatus(HAL_UARTEx_ReceiveToIdle_DMA(uart_, rx_buffer_, rx_capacity_));
}

ResultCode Class_UartDma::SendAsync(uint8_t* data, uint16_t length)
{
    if (!IsBound()) {
        return ResultCode::ConfigError;
    }

    if (data == nullptr || length == 0U) {
        return ResultCode::InvalidData;
    }

    return MapHalStatus(HAL_UART_Transmit_DMA(uart_, data, length));
}

void Class_UartDma::OnRxEventIsr(uint16_t received_length)
{
    rx_received_length_ = received_length;
    rx_event_pending_ = true;
}

bool Class_UartDma::TakeRxEvent(uint16_t& received_length)
{
    if (!rx_event_pending_) {
        return false;
    }

    received_length = rx_received_length_;
    rx_event_pending_ = false;
    return true;
}

ResultCode Class_UartDma::MapHalStatus(HAL_StatusTypeDef status) const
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
