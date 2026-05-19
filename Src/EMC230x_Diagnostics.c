#include "EMC230x_Private.h"

/*
 * EMC230x_Diagnostics.c
 *
 * Responsibilities:
 *   - Read watchdog / stall / spin-fail / drive-fail status
 *   - Provide per-fan fault helper APIs
 *   - Clear latched read-then-clear status bits by reading them
 *
 * Important datasheet behavior:
 *   The status registers are RC = read-then-clear.
 *   Reading a status register clears the latched bit only if the underlying
 *   error condition has been removed.
 */

/* -------------------------------------------------------------------------- */
/* Local helpers                                                              */
/* -------------------------------------------------------------------------- */

static uint8_t EMC230x_ActiveFanMask(const EMC230x_Handle_t *dev) {
  uint8_t mask = 0U;
  uint8_t i;

  if (dev == NULL || dev->fan_count == 0U) {
    return 0U;
  }

  for (i = 0U; i < dev->fan_count && i < EMC230X_MAX_FANS; i++) {
    mask |= (uint8_t)(1U << i);
  }

  return mask;
}

static void EMC230x_ClearFaultStruct(EMC230x_Faults_t *faults) {
  uint8_t i;

  if (faults == NULL) {
    return;
  }

  faults->watchdog = false;

  for (i = 0U; i < EMC230X_MAX_FANS; i++) {
    faults->fan_stall[i] = false;
    faults->fan_spin_fail[i] = false;
    faults->drive_fail[i] = false;
  }
}

static EMC230x_Status_t EMC230x_ReadFanFaultBit(EMC230x_Handle_t *dev,
                                                EMC230x_Fan_t fan,
                                                uint8_t status_reg,
                                                bool *fault_active) {
  EMC230x_Status_t status;
  uint8_t reg_value;
  uint8_t fan_mask;

  if (fault_active == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  fan_mask = EMC230x_FanToMask(fan);

  status = EMC230x_ReadReg(dev, status_reg, &reg_value);
  if (status != EMC230X_OK) {
    return status;
  }

  *fault_active = ((reg_value & fan_mask) != 0U);

  return EMC230X_OK;
}

/* -------------------------------------------------------------------------- */
/* Public diagnostics                                                         */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_GetFaults(EMC230x_Handle_t *dev,
                                   EMC230x_Faults_t *faults) {
  EMC230x_Status_t status;
  uint8_t fan_status;
  uint8_t stall_status;
  uint8_t spin_status;
  uint8_t drive_fail_status;
  uint8_t active_mask;
  uint8_t i;

  if (faults == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  EMC230x_ClearFaultStruct(faults);

  /*
   * Read summary status first.
   *
   * Note: FAN_STATUS is read-then-clear. Reading it may clear WATCH and
   * summary bits if the underlying condition has been removed.
   */
  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_STATUS, &fan_status);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Read individual fan status registers.
   *
   * These are also read-then-clear, but bits remain set if the physical
   * condition is still present.
   */
  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_STALL_STATUS, &stall_status);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_SPIN_STATUS, &spin_status);
  if (status != EMC230X_OK) {
    return status;
  }

  status =
      EMC230x_ReadReg(dev, EMC230X_REG_DRIVE_FAIL_STATUS, &drive_fail_status);
  if (status != EMC230X_OK) {
    return status;
  }

  active_mask = EMC230x_ActiveFanMask(dev);

  faults->watchdog = ((fan_status & EMC230X_FAN_STATUS_WATCH) != 0U);

  stall_status &= active_mask;
  spin_status &= active_mask;
  drive_fail_status &= active_mask;

  for (i = 0U; i < dev->fan_count && i < EMC230X_MAX_FANS; i++) {
    uint8_t mask = (uint8_t)(1U << i);

    faults->fan_stall[i] = ((stall_status & mask) != 0U);

    faults->fan_spin_fail[i] = ((spin_status & mask) != 0U);

    faults->drive_fail[i] = ((drive_fail_status & mask) != 0U);
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_ClearFaults(EMC230x_Handle_t *dev) {
  EMC230x_Status_t status;
  uint8_t dummy;

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * There is no write-one-to-clear behavior here.
   * These status bits are cleared by reading, provided the underlying
   * condition has been removed.
   */

  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_STATUS, &dummy);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_STALL_STATUS, &dummy);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_FAN_SPIN_STATUS, &dummy);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_DRIVE_FAIL_STATUS, &dummy);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_IsFanStalled(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      bool *is_stalled) {
  return EMC230x_ReadFanFaultBit(dev, fan, EMC230X_REG_FAN_STALL_STATUS,
                                 is_stalled);
}

EMC230x_Status_t EMC230x_IsFanSpinFailed(EMC230x_Handle_t *dev,
                                         EMC230x_Fan_t fan,
                                         bool *is_spin_failed) {
  return EMC230x_ReadFanFaultBit(dev, fan, EMC230X_REG_FAN_SPIN_STATUS,
                                 is_spin_failed);
}

EMC230x_Status_t EMC230x_IsDriveFailed(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       bool *is_drive_failed) {
  return EMC230x_ReadFanFaultBit(dev, fan, EMC230X_REG_DRIVE_FAIL_STATUS,
                                 is_drive_failed);
}
