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

function Read-LayerText {
    param([string]$Path)

    $text = ""
    foreach ($file in Get-ChildItem -Path $Path -File -Recurse) {
        $text += Read-Text $file.FullName
        $text += "`n"
    }
    return $text
}

$repoRoot = (Resolve-Path "$ProjectRoot/..").Path
$userRoot = Join-Path $repoRoot "User"
$taskBridge = Join-Path $userRoot "Task/task_bridge.cpp"
$dartSystemHeader = Join-Path $userRoot "Application/app_dart_system.h"
$servoConfig = Join-Path $userRoot "Config/servo_config.cpp"

$requiredUserDirs = @(
    "Common",
    "Config",
    "Driver",
    "Device",
    "Algorithm",
    "Application",
    "Task"
)

foreach ($dir in $requiredUserDirs) {
    Assert-True (Test-Path (Join-Path $userRoot $dir)) "Missing User/$dir directory"
}

Assert-True (Test-Path $dartSystemHeader) "Missing Class_DartSystem header"
Assert-True (Test-Path (Join-Path $userRoot "Application/app_dart_system.cpp")) "Missing Class_DartSystem source"
Assert-True (Test-Path $taskBridge) "Missing task_bridge.cpp"

$taskText = Read-Text $taskBridge
$dartText = Read-Text $dartSystemHeader
$applicationText = Read-LayerText (Join-Path $userRoot "Application")
$deviceText = Read-LayerText (Join-Path $userRoot "Device")
$algorithmText = Read-LayerText (Join-Path $userRoot "Algorithm")
$userText = Read-LayerText $userRoot

$requiredCompositionRootTerms = @(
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
    "static Class_DartSystem dart_system"
)

foreach ($needle in $requiredCompositionRootTerms) {
    Assert-True ($taskText.Contains($needle)) "Missing Task composition root term '$needle'"
}

$requiredDartSystemMembers = @(
    "Class_Bmi088 bmi088_",
    "Class_Servo servos_[kSurfaceCount]",
    "Class_ImuHeater imu_heater_",
    "Class_XTailMixer xtail_mixer_",
    "Class_AttitudeEstimator attitude_estimator_",
    "SystemStatus system_status_"
)

foreach ($needle in $requiredDartSystemMembers) {
    Assert-True ($dartText.Contains($needle)) "Missing Class_DartSystem member '$needle'"
}

$forbiddenDriverMembers = @(
    "Class_SpiBus spi_",
    "Class_GpioPin gpio_",
    "Class_PwmChannel pwm_",
    "Class_UartDma uart_",
    "Class_Timebase timebase_"
)

foreach ($needle in $forbiddenDriverMembers) {
    Assert-True (-not $dartText.Contains($needle)) "Class_DartSystem owns Driver value member '$needle'"
}

$forbiddenHalTerms = @(
    "HAL_",
    "SPI_HandleTypeDef",
    "TIM_HandleTypeDef",
    "UART_HandleTypeDef",
    "GPIO_TypeDef"
)

foreach ($needle in $forbiddenHalTerms) {
    Assert-True (-not $applicationText.Contains($needle)) "Application layer leaks HAL term '$needle'"
    Assert-True (-not $deviceText.Contains($needle)) "Device layer leaks HAL term '$needle'"
    Assert-True (-not $algorithmText.Contains($needle)) "Algorithm layer leaks HAL term '$needle'"
}

$forbiddenAlgorithmDependencies = @(
    "Driver/",
    "Device/",
    "Application/",
    "Task/"
)

foreach ($needle in $forbiddenAlgorithmDependencies) {
    Assert-True (-not $algorithmText.Contains($needle)) "Algorithm layer has forbidden dependency '$needle'"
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
    ".Mix(",
    ".Update(",
    ".Reset("
)

foreach ($needle in $forbiddenTaskRuntimeTerms) {
    Assert-True (-not $taskText.Contains($needle)) "Task contains forbidden runtime call '$needle'"
}

$forbiddenScopeTerms = @(
    "Class_FlightController",
    "Class_HostCommunication",
    "A133P_HEADER",
    "A133P_FRAME",
    "BMI088_REG",
    "ReadRegister",
    "WriteRegister",
    "PID",
    "Class_Scheduler",
    "EventQueue",
    "namespace ",
    "new ",
    "delete "
)

foreach ($needle in $forbiddenScopeTerms) {
    Assert-True (-not $userText.Contains($needle)) "Forbidden Stage 2 scope term '$needle'"
}

$servoText = Read-Text $servoConfig
$unassignedCount = ([regex]::Matches($servoText, "PwmChannelId::Unassigned")).Count
Assert-True ($unassignedCount -eq 4) "ServoConfig must keep four unassigned PWM channel ids"
Assert-True (-not $servoText.Contains("PwmChannelId::Tim1Ch")) "ServoConfig must not guess logical Servo to TIM1 channel mapping"

$forbiddenFiles = @(
    "class_flight_controller.h",
    "class_flight_controller.cpp",
    "class_host_communication.h",
    "class_host_communication.cpp",
    "class_scheduler.h",
    "class_scheduler.cpp",
    "class_event_queue.h",
    "class_event_queue.cpp",
    "class_pid.h",
    "class_pid.cpp"
)

foreach ($file in $forbiddenFiles) {
    Assert-True (-not (Test-Path (Join-Path $userRoot $file))) "Forbidden Stage 2 file exists at User root: $file"
    Assert-True (-not (Get-ChildItem -Path $userRoot -Recurse -File -Filter $file)) "Forbidden Stage 2 file exists: $file"
}

$xtailSource = Read-Text (Join-Path $userRoot "Algorithm/alg_xtail_mixer.cpp")
$estimatorSource = Read-Text (Join-Path $userRoot "Algorithm/alg_attitude_estimator.cpp")
Assert-True (-not $xtailSource.Contains("Mix(")) "XTail mixer math must remain unimplemented"
Assert-True (-not $estimatorSource.Contains("Reset(")) "Attitude estimator Reset must remain unimplemented"
Assert-True (-not $estimatorSource.Contains("Update(")) "Attitude estimator Update must remain unimplemented"

Write-Host "Framework contract checks passed."

