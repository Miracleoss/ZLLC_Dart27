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
$applicationRoot = Join-Path $repoRoot "User/Application"
$taskBridge = Join-Path $repoRoot "User/Task/task_bridge.cpp"
$deviceRoot = Join-Path $repoRoot "User/Device"
$algorithmRoot = Join-Path $repoRoot "User/Algorithm"
$keilProject = Join-Path $ProjectRoot "A133P_Dart.uvprojx"
$eideProject = Join-Path $ProjectRoot ".eide/eide.yml"

Assert-True (Test-Path $applicationRoot) "Missing User/Application directory"

$applicationFiles = @(
    "app_dart_system.h",
    "app_dart_system.cpp"
)

foreach ($file in $applicationFiles) {
    Assert-True (Test-Path (Join-Path $applicationRoot $file)) "Missing User/Application/$file"
}

$dartSystemHeader = Read-Text (Join-Path $applicationRoot "app_dart_system.h")
$dartSystemSource = Read-Text (Join-Path $applicationRoot "app_dart_system.cpp")
$applicationText = $dartSystemHeader + "`n" + $dartSystemSource

$requiredHeaderTerms = @(
    "class Class_DartSystem",
    "Class_DartSystem()",
    "ResultCode BindBmi088(",
    "ResultCode BindImuHeater(",
    "bool IsBmi088Bound() const",
    "bool IsImuHeaterBound() const",
    "bool IsServoBound(uint32_t index) const",
    "Class_Bmi088 bmi088_",
    "Class_Servo servos_[kSurfaceCount]",
    "Class_ImuHeater imu_heater_",
    "Class_XTailMixer xtail_mixer_",
    "Class_AttitudeEstimator attitude_estimator_",
    "SystemStatus system_status_"
)

foreach ($needle in $requiredHeaderTerms) {
    Assert-True ($dartSystemHeader.Contains($needle)) "Missing Class_DartSystem API/member '$needle'"
}

$forbiddenApplicationTerms = @(
    "HAL_", "SPI_HandleTypeDef", "TIM_HandleTypeDef", "UART_HandleTypeDef", "GPIO_TypeDef",
    "Start(", "Run(", "Update(", "Process(", "ControlLoop(", "Execute(", "Arm(", "Disarm(", "Failsafe(",
    "FlightController", "HostCommunication", "Protocol", "Scheduler", "EventQueue", "StateMachine",
    "new ", "delete ", "namespace "
)

foreach ($needle in $forbiddenApplicationTerms) {
    Assert-True (-not $applicationText.Contains($needle)) "Forbidden Application content '$needle'"
}

$forbiddenDriverValueMembers = @(
    "Class_SpiBus spi_",
    "Class_SpiBus spi",
    "Class_GpioPin gpio_",
    "Class_GpioPin gpio",
    "Class_PwmChannel pwm_",
    "Class_PwmChannel pwm",
    "Class_UartDma uart_",
    "Class_UartDma uart",
    "Class_Timebase timebase_",
    "Class_Timebase timebase"
)

foreach ($needle in $forbiddenDriverValueMembers) {
    Assert-True (-not $dartSystemHeader.Contains($needle)) "Driver value member in Class_DartSystem: '$needle'"
}

$taskText = Read-Text $taskBridge

$requiredTaskTerms = @(
    "static Class_SpiBus bmi088_spi",
    "static Class_GpioPin bmi088_acc_cs",
    "static Class_GpioPin bmi088_gyro_cs",
    "static Class_PwmChannel tim1_pwm_ch1",
    "static Class_PwmChannel tim1_pwm_ch2",
    "static Class_PwmChannel tim1_pwm_ch3",
    "static Class_PwmChannel tim1_pwm_ch4",
    "static Class_PwmChannel imu_heater_pwm",
    "static Class_UartDma host_uart",
    "static Class_Timebase system_timebase",
    "static Class_DartSystem dart_system",
    "bmi088_spi.Bind(&hspi1)",
    "bmi088_acc_cs.Bind(BMI088_ACC_CS_GPIO_Port, BMI088_ACC_CS_Pin)",
    "bmi088_gyro_cs.Bind(BMI088_GYRO_CS_GPIO_Port, BMI088_GYRO_CS_Pin)",
    "tim1_pwm_ch1.Bind(&htim1, TIM_CHANNEL_1, 1000000U)",
    "tim1_pwm_ch2.Bind(&htim1, TIM_CHANNEL_2, 1000000U)",
    "tim1_pwm_ch3.Bind(&htim1, TIM_CHANNEL_3, 1000000U)",
    "tim1_pwm_ch4.Bind(&htim1, TIM_CHANNEL_4, 1000000U)",
    "imu_heater_pwm.Bind(&htim3, TIM_CHANNEL_3, 84000000U)",
    "host_uart.Bind(&huart1)",
    "system_timebase.Bind(&htim5)",
    "dart_system.BindBmi088(&bmi088_spi, &bmi088_acc_cs, &bmi088_gyro_cs)",
    "dart_system.BindImuHeater(&imu_heater_pwm)"
)

foreach ($needle in $requiredTaskTerms) {
    Assert-True ($taskText.Contains($needle)) "Missing Task composition root content '$needle'"
}

$forbiddenTaskRuntimeTerms = @(
    ".Start(",
    ".Transfer(",
    ".SetDutyCycle(",
    ".SetCompareTicks(",
    ".SetPulseWidthUs(",
    ".StartReceiveToIdle(",
    ".SendAsync(",
    ".OnTickIsr(",
    ".OnRxEventIsr(",
    ".SetHigh(",
    ".SetLow(",
    ".Write(",
    "HAL_TIM_PeriodElapsedCallback",
    "HAL_UARTEx_RxEventCallback",
    "HAL_GPIO_EXTI_Callback"
)

foreach ($needle in $forbiddenTaskRuntimeTerms) {
    Assert-True (-not $taskText.Contains($needle)) "Forbidden Task runtime wiring '$needle'"
}

Assert-True (-not $taskText.Contains("servos_[0].Bind")) "Servo 1 must remain unbound"
Assert-True (-not $taskText.Contains("servos_[1].Bind")) "Servo 2 must remain unbound"
Assert-True (-not $taskText.Contains("servos_[2].Bind")) "Servo 3 must remain unbound"
Assert-True (-not $taskText.Contains("servos_[3].Bind")) "Servo 4 must remain unbound"

$deviceText = ""
foreach ($file in Get-ChildItem -Path $deviceRoot -File) {
    $deviceText += Read-Text $file.FullName
}

$algorithmText = ""
foreach ($file in Get-ChildItem -Path $algorithmRoot -File) {
    $algorithmText += Read-Text $file.FullName
}

Assert-True (-not $deviceText.Contains("HAL_")) "Device layer must not call HAL_*"
Assert-True (-not $algorithmText.Contains("HAL_")) "Algorithm layer must not call HAL_*"

$keilText = Read-Text $keilProject
$eideText = Read-Text $eideProject

Assert-True ($keilText.Contains("../User/Application")) "Keil include path missing ../User/Application"
Assert-True ($keilText.Contains("<GroupName>Application/User/Application</GroupName>")) "Keil Application group missing"
Assert-True ($eideText.Contains("../User/Application")) "EIDE include path missing ../User/Application"

foreach ($file in $applicationFiles) {
    Assert-True ($keilText.Contains("../User/Application/$file")) "Keil project missing User/Application/$file"
    Assert-True ($eideText.Contains("../User/Application/$file")) "EIDE project missing User/Application/$file"
}

Write-Host "Application contract checks passed."

