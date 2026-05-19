/*
 * fault_readback.c
 *
 * Fault readback example for the EMC230x STM32 HAL driver.
 *
 * This file is a copy-paste application snippet, not a complete STM32 project.
 */

#include "EMC230x.h"

extern I2C_HandleTypeDef hi2c1;

static EMC230x_Handle_t fanctl = {.hi2c = &hi2c1,
                                  .address_7bit = 0x2E,
                                  .device = EMC230X_DEVICE_2303,
                                  .fan_count = 3,
                                  .timeout_ms = EMC230X_DEFAULT_TIMEOUT_MS};

void EMC230x_FaultReadbackExample(void) {
  EMC230x_Status_t status;
  EMC230x_Faults_t faults;

  status = EMC230x_Init(&fanctl);
  if (status != EMC230X_OK) {
    return;
  }

  EMC230x_ClearFaults(&fanctl);

  EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 50U);
  HAL_Delay(3000);

  status = EMC230x_GetFaults(&fanctl, &faults);
  if (status != EMC230X_OK) {
    return;
  }

  if (faults.watchdog) {
    /* Host communication watchdog triggered */
  }

  if (faults.fan_stall[EMC230X_FAN_1]) {
    /* Fan 1 stalled */
  }

  if (faults.fan_spin_fail[EMC230X_FAN_1]) {
    /* Fan 1 failed spin-up */
  }

  if (faults.drive_fail[EMC230X_FAN_1]) {
    /* Fan 1 could not reach target RPM */
  }
}
