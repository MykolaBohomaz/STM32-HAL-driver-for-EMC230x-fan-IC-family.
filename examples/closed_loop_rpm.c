/*
 * closed_loop_rpm.c
 *
 * Closed-loop RPM / FSC example for the EMC230x STM32 HAL driver.
 *
 * This file is a copy-paste application snippet, not a complete STM32 project.
 */

#include "EMC230x.h"

extern I2C_HandleTypeDef hi2c1;

static EMC230x_Handle_t fanctl = {
    .hi2c = &hi2c1,
    .address_7bit = 0x2E,
    .device = EMC230X_DEVICE_2303,
    .fan_count = 3,
    .timeout_ms = EMC230X_DEFAULT_TIMEOUT_MS
};

void EMC230x_ClosedLoopRpmExample(void)
{
    EMC230x_Status_t status;
    uint16_t rpm = 0U;

    status = EMC230x_Init(&fanctl);
    if (status != EMC230X_OK) {
        return;
    }

    EMC230x_PwmConfig_t pwm_cfg = {
        .output_type = EMC230X_PWM_OUTPUT_OPEN_DRAIN,
        .polarity = EMC230X_PWM_POLARITY_NORMAL,
        .base_frequency = EMC230X_PWM_BASE_26000_HZ,
        .frequency_divider = 1U
    };

    EMC230x_TachConfig_t tach_cfg = {
        .update_time = EMC230X_UPDATE_400_MS,
        .edges = EMC230X_EDGES_5,
        .range = EMC230X_RANGE_500_RPM,
        .glitch_filter_enabled = false
    };

    EMC230x_SpinConfig_t spin_cfg = {
        .level = EMC230X_SPIN_LEVEL_60_PERCENT,
        .time = EMC230X_SPIN_TIME_500_MS,
        .no_kick = false,
        .drive_fail_count = EMC230X_DRIVE_FAIL_DISABLED
    };

    EMC230x_FscTuning_t tuning = {
        .proportional = EMC230X_GAIN_4X,
        .integral = EMC230X_GAIN_4X,
        .derivative = EMC230X_GAIN_4X,
        .derivative_option = EMC230X_DERIVATIVE_NONE,
        .error_window = EMC230X_ERROR_WINDOW_100_RPM
    };

    EMC230x_SetPwmConfig(&fanctl, EMC230X_FAN_1, &pwm_cfg);
    EMC230x_SetTachConfig(&fanctl, EMC230X_FAN_1, &tach_cfg);
    EMC230x_SetSpinConfig(&fanctl, EMC230X_FAN_1, &spin_cfg);
    EMC230x_SetFscTuning(&fanctl, EMC230X_FAN_1, &tuning);

    EMC230x_SetMinimumDrivePercent(&fanctl, EMC230X_FAN_1, 35U);
    EMC230x_SetMaxStep(&fanctl, EMC230X_FAN_1, 16U);

    status = EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 3000U);
    if (status != EMC230X_OK) {
        return;
    }

    HAL_Delay(6000);

    EMC230x_GetRPM(&fanctl, EMC230X_FAN_1, &rpm);

    EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 0U);
}
