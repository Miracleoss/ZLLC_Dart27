param(
    [string]$ProjectRoot = (Resolve-Path "$PSScriptRoot/..").Path
)

$ErrorActionPreference = "Stop"

function Assert-True {
    param(
        [bool]$Condition,
        [string]$Message
    )

    if (-not $Condition) {
        throw $Message
    }
}

function Read-Text {
    param([string]$Path)

    return Get-Content -Raw -Encoding UTF8 $Path
}

$repoRoot = (Resolve-Path "$ProjectRoot/..").Path
$driverRoot = Join-Path $repoRoot "User/Driver"
$keilProject = Join-Path $ProjectRoot "A133P_Dart.uvprojx"
$eideProject = Join-Path $ProjectRoot ".eide/eide.yml"

$headers = @(
    "drv_gpio_pin.h",
    "drv_spi_bus.h",
    "drv_pwm_channel.h",
    "drv_timebase.h",
    "drv_uart_dma.h"
)

$sources = @(
    "drv_gpio_pin.cpp",
    "drv_spi_bus.cpp",
    "drv_pwm_channel.cpp",
    "drv_timebase.cpp",
    "drv_uart_dma.cpp"
)

Assert-True (Test-Path $driverRoot) "Missing User/Driver directory"

foreach ($file in ($headers + $sources)) {
    Assert-True (Test-Path (Join-Path $driverRoot $file)) "Missing User/Driver/$file"
}

$contracts = @{
    "drv_gpio_pin.h" = @(
        "class Class_GpioPin",
        "ResultCode Bind(GPIO_TypeDef* port, uint16_t pin)",
        "bool IsBound() const",
        "ResultCode SetHigh()",
        "ResultCode SetLow()",
        "ResultCode Write(bool high)",
        "ResultCode Read(bool& high) const"
    )
    "drv_spi_bus.h" = @(
        "class Class_SpiBus",
        "ResultCode Bind(SPI_HandleTypeDef* handle)",
        "ResultCode Transfer(const uint8_t* tx, uint8_t* rx, uint16_t length, uint32_t timeout_ms)"
    )
    "drv_pwm_channel.h" = @(
        "class Class_PwmChannel",
        "ResultCode Bind(TIM_HandleTypeDef* timer, uint32_t channel, uint32_t counter_frequency_hz)",
        "ResultCode Start()",
        "ResultCode Stop()",
        "ResultCode SetCompareTicks(uint32_t ticks)",
        "ResultCode SetDutyCycle(float duty_0_to_1)",
        "ResultCode SetPulseWidthUs(uint32_t pulse_width_us)"
    )
    "drv_timebase.h" = @(
        "class Class_Timebase",
        "ResultCode Bind(TIM_HandleTypeDef* timer)",
        "void OnTickIsr()",
        "uint32_t NowMs() const"
    )
    "drv_uart_dma.h" = @(
        "class Class_UartDma",
        "ResultCode Bind(UART_HandleTypeDef* uart)",
        "ResultCode StartReceiveToIdle(uint8_t* buffer, uint16_t capacity)",
        "ResultCode SendAsync(uint8_t* data, uint16_t length)",
        "void OnRxEventIsr(uint16_t received_length)",
        "bool TakeRxEvent(uint16_t& received_length)",
        "volatile bool rx_event_pending_",
        "volatile uint16_t rx_received_length_"
    )
}

foreach ($entry in $contracts.GetEnumerator()) {
    $content = Read-Text (Join-Path $driverRoot $entry.Key)
    foreach ($needle in $entry.Value) {
        Assert-True ($content.Contains($needle)) "Missing contract '$needle' in $($entry.Key)"
    }
}

$forbiddenDriverTerms = @(
    "hspi1", "htim1", "htim3", "htim5", "huart1",
    "spi.h", "tim.h", "usart.h",
    "SERVO_NEUTRAL_US", "BMI088_REG_CHIP_ID", "BMI088_ACC_CS",
    "HEATER_TARGET_TEMP", "A133P_HEADER", "XTail",
    "Roll", "Pitch", "Yaw",
    "new ", "delete ", "std::vector", "iostream", "dynamic_cast", "typeid", "virtual "
)

foreach ($file in ($headers + $sources)) {
    $content = Read-Text (Join-Path $driverRoot $file)
    foreach ($needle in $forbiddenDriverTerms) {
        Assert-True (-not $content.Contains($needle)) "Forbidden Driver content '$needle' in $file"
    }
}

$uartHeader = Read-Text (Join-Path $driverRoot "drv_uart_dma.h")
$uartSource = Read-Text (Join-Path $driverRoot "drv_uart_dma.cpp")

Assert-True (-not $uartHeader.Contains("GetLastRxSize")) "Class_UartDma must not expose GetLastRxSize as the RX event consumption API"
Assert-True (-not $uartSource.Contains("GetLastRxSize")) "Class_UartDma must not implement GetLastRxSize as the RX event consumption API"
Assert-True (-not $uartHeader.Contains("void OnRxEvent(uint16_t size)")) "Class_UartDma must expose ISR-specific RX event naming"
Assert-True ($uartSource.Contains("rx_event_pending_ = true")) "OnRxEventIsr must set the RX pending flag"
Assert-True ($uartSource.Contains("rx_event_pending_ = false")) "TakeRxEvent must clear the RX pending flag"

$keilText = Read-Text $keilProject
$eideText = Read-Text $eideProject

Assert-True ($keilText.Contains("../User/Driver")) "Keil include path missing ../User/Driver"
Assert-True ($keilText.Contains("<GroupName>Application/User/Driver</GroupName>")) "Keil Driver group missing"

foreach ($file in ($headers + $sources)) {
    Assert-True ($keilText.Contains("../User/Driver/$file")) "Keil project missing $file"
    Assert-True ($eideText.Contains("../User/Driver/$file")) "EIDE project missing $file"
}

Assert-True ($eideText.Contains("../User/Driver")) "EIDE include path missing ../User/Driver"

Write-Host "Driver contract checks passed."

