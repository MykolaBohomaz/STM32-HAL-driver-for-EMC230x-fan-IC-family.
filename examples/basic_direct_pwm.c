/*
 * basic_direct_pwm.c
 *
 * Minimal direct PWM duty example for the EMC230x STM32 HAL driver.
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

void EMC230x_BasicDirectPwmExample(void)
{
    EMC230x_Status_t status;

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

    EMC230x_SetPwmConfig(&fanctl, EMC230X_FAN_1, &pwm_cfg);

    EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 30U);
    HAL_Delay(3000);

    EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 60U);
    HAL_Delay(3000);

    EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 100U);
    HAL_Delay(3000);

    EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 0U);
}
