#include "EMC230x_Private.h"

/*
 * EMC230x_RegAccess.c
 *
 * Responsibilities:
 *   - Low-level register read/write/update
 *   - Block read/write
 *   - Device/fan validation helpers
 *   - Shared per-fan register map
 *   - Common bitfield builders
 *   - Common tach 13-bit read/write helpers
 *
 * This file should NOT contain high-level fan-control logic.
 */

/* -------------------------------------------------------------------------- */
/* Shared fan register map                                                    */
/* -------------------------------------------------------------------------- */

const EMC230x_FanRegs_t EMC230x_fan_regs[EMC230X_MAX_FANS] = {
    {.setting = EMC230X_REG_FAN1_SETTING,
     .pwm_divide = EMC230X_REG_PWM1_DIVIDE,
     .config1 = EMC230X_REG_FAN1_CONFIG1,
     .config2 = EMC230X_REG_FAN1_CONFIG2,
     .gain = EMC230X_REG_GAIN1,
     .spinup = EMC230X_REG_FAN1_SPINUP,
     .max_step = EMC230X_REG_FAN1_MAX_STEP,
     .min_drive = EMC230X_REG_FAN1_MIN_DRIVE,
     .valid_tach = EMC230X_REG_FAN1_VALID_TACH,
     .drive_fail_low = EMC230X_REG_FAN1_DRIVE_FAIL_LOW,
     .drive_fail_high = EMC230X_REG_FAN1_DRIVE_FAIL_HIGH,
     .tach_target_low = EMC230X_REG_TACH1_TARGET_LOW,
     .tach_target_high = EMC230X_REG_TACH1_TARGET_HIGH,
     .tach_read_high = EMC230X_REG_TACH1_READ_HIGH,
     .tach_read_low = EMC230X_REG_TACH1_READ_LOW},
    {.setting = EMC230X_REG_FAN2_SETTING,
     .pwm_divide = EMC230X_REG_PWM2_DIVIDE,
     .config1 = EMC230X_REG_FAN2_CONFIG1,
     .config2 = EMC230X_REG_FAN2_CONFIG2,
     .gain = EMC230X_REG_GAIN2,
     .spinup = EMC230X_REG_FAN2_SPINUP,
     .max_step = EMC230X_REG_FAN2_MAX_STEP,
     .min_drive = EMC230X_REG_FAN2_MIN_DRIVE,
     .valid_tach = EMC230X_REG_FAN2_VALID_TACH,
     .drive_fail_low = EMC230X_REG_FAN2_DRIVE_FAIL_LOW,
     .drive_fail_high = EMC230X_REG_FAN2_DRIVE_FAIL_HIGH,
     .tach_target_low = EMC230X_REG_TACH2_TARGET_LOW,
     .tach_target_high = EMC230X_REG_TACH2_TARGET_HIGH,
     .tach_read_high = EMC230X_REG_TACH2_READ_HIGH,
     .tach_read_low = EMC230X_REG_TACH2_READ_LOW},
    {.setting = EMC230X_REG_FAN3_SETTING,
     .pwm_divide = EMC230X_REG_PWM3_DIVIDE,
     .config1 = EMC230X_REG_FAN3_CONFIG1,
     .config2 = EMC230X_REG_FAN3_CONFIG2,
     .gain = EMC230X_REG_GAIN3,
     .spinup = EMC230X_REG_FAN3_SPINUP,
     .max_step = EMC230X_REG_FAN3_MAX_STEP,
     .min_drive = EMC230X_REG_FAN3_MIN_DRIVE,
     .valid_tach = EMC230X_REG_FAN3_VALID_TACH,
     .drive_fail_low = EMC230X_REG_FAN3_DRIVE_FAIL_LOW,
     .drive_fail_high = EMC230X_REG_FAN3_DRIVE_FAIL_HIGH,
     .tach_target_low = EMC230X_REG_TACH3_TARGET_LOW,
     .tach_target_high = EMC230X_REG_TACH3_TARGET_HIGH,
     .tach_read_high = EMC230X_REG_TACH3_READ_HIGH,
     .tach_read_low = EMC230X_REG_TACH3_READ_LOW},
    {.setting = EMC230X_REG_FAN4_SETTING,
     .pwm_divide = EMC230X_REG_PWM4_DIVIDE,
     .config1 = EMC230X_REG_FAN4_CONFIG1,
     .config2 = EMC230X_REG_FAN4_CONFIG2,
     .gain = EMC230X_REG_GAIN4,
     .spinup = EMC230X_REG_FAN4_SPINUP,
     .max_step = EMC230X_REG_FAN4_MAX_STEP,
     .min_drive = EMC230X_REG_FAN4_MIN_DRIVE,
     .valid_tach = EMC230X_REG_FAN4_VALID_TACH,
     .drive_fail_low = EMC230X_REG_FAN4_DRIVE_FAIL_LOW,
     .drive_fail_high = EMC230X_REG_FAN4_DRIVE_FAIL_HIGH,
     .tach_target_low = EMC230X_REG_TACH4_TARGET_LOW,
     .tach_target_high = EMC230X_REG_TACH4_TARGET_HIGH,
     .tach_read_high = EMC230X_REG_TACH4_READ_HIGH,
     .tach_read_low = EMC230X_REG_TACH4_READ_LOW},
    {.setting = EMC230X_REG_FAN5_SETTING,
     .pwm_divide = EMC230X_REG_PWM5_DIVIDE,
     .config1 = EMC230X_REG_FAN5_CONFIG1,
     .config2 = EMC230X_REG_FAN5_CONFIG2,
     .gain = EMC230X_REG_GAIN5,
     .spinup = EMC230X_REG_FAN5_SPINUP,
     .max_step = EMC230X_REG_FAN5_MAX_STEP,
     .min_drive = EMC230X_REG_FAN5_MIN_DRIVE,
     .valid_tach = EMC230X_REG_FAN5_VALID_TACH,
     .drive_fail_low = EMC230X_REG_FAN5_DRIVE_FAIL_LOW,
     .drive_fail_high = EMC230X_REG_FAN5_DRIVE_FAIL_HIGH,
     .tach_target_low = EMC230X_REG_TACH5_TARGET_LOW,
     .tach_target_high = EMC230X_REG_TACH5_TARGET_HIGH,
     .tach_read_high = EMC230X_REG_TACH5_READ_HIGH,
     .tach_read_low = EMC230X_REG_TACH5_READ_LOW}};

/* -------------------------------------------------------------------------- */
/* Internal local helpers                                                     */
/* -------------------------------------------------------------------------- */

static uint16_t EMC230x_HALAddress(const EMC230x_Handle_t *dev) {
  return (uint16_t)(dev->address_7bit << 1U);
}

static uint32_t EMC230x_GetTimeout(const EMC230x_Handle_t *dev) {
  if (dev->timeout_ms == 0U) {
    return EMC230X_DEFAULT_TIMEOUT_MS;
  }

  return dev->timeout_ms;
}

/* -------------------------------------------------------------------------- */
/* Validation helpers                                                         */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ValidateHandle(const EMC230x_Handle_t *dev) {
  if (dev == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  if (dev->hi2c == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  if (dev->address_7bit == 0U || dev->address_7bit > 0x7FU) {
    return EMC230X_INVALID_PARAM;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_ValidateFan(const EMC230x_Handle_t *dev,
                                     EMC230x_Fan_t fan) {
  EMC230x_Status_t status = EMC230x_ValidateHandle(dev);

  if (status != EMC230X_OK) {
    return status;
  }

  if ((uint8_t)fan >= EMC230X_MAX_FANS) {
    return EMC230X_INVALID_PARAM;
  }

  if ((uint8_t)fan >= dev->fan_count) {
    return EMC230X_INVALID_PARAM;
  }

  return EMC230X_OK;
}

uint8_t EMC230x_DeviceToFanCount(EMC230x_Device_t device) {
  switch (device) {
  case EMC230X_DEVICE_2301:
    return 1U;

  case EMC230X_DEVICE_2302:
    return 2U;

  case EMC230X_DEVICE_2303:
    return 3U;

  case EMC230X_DEVICE_2305:
    return 5U;

  default:
    return 0U;
  }
}

EMC230x_Device_t EMC230x_ProductIdToDevice(uint8_t product_id) {
  switch (product_id) {
  case EMC230X_PRODUCT_ID_2301:
    return EMC230X_DEVICE_2301;

  case EMC230X_PRODUCT_ID_2302:
    return EMC230X_DEVICE_2302;

  case EMC230X_PRODUCT_ID_2303:
    return EMC230X_DEVICE_2303;

  case EMC230X_PRODUCT_ID_2305:
    return EMC230X_DEVICE_2305;

  default:
    return EMC230X_DEVICE_UNKNOWN;
  }
}

uint8_t EMC230x_FanToMask(EMC230x_Fan_t fan) {
  if ((uint8_t)fan >= EMC230X_MAX_FANS) {
    return 0U;
  }

  return (uint8_t)(1U << (uint8_t)fan);
}

/* -------------------------------------------------------------------------- */
/* Low-level register access                                                  */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ReadReg(EMC230x_Handle_t *dev, uint8_t reg,
                                 uint8_t *value) {
  HAL_StatusTypeDef hal_status;

  if (EMC230x_ValidateHandle(dev) != EMC230X_OK || value == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  hal_status = HAL_I2C_Mem_Read(dev->hi2c, EMC230x_HALAddress(dev), reg,
                                I2C_MEMADD_SIZE_8BIT, value, 1U,
                                EMC230x_GetTimeout(dev));

  if (hal_status != HAL_OK) {
    return EMC230X_COMM_ERROR;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_WriteReg(EMC230x_Handle_t *dev, uint8_t reg,
                                  uint8_t value) {
  HAL_StatusTypeDef hal_status;

  if (EMC230x_ValidateHandle(dev) != EMC230X_OK) {
    return EMC230X_INVALID_PARAM;
  }

  hal_status = HAL_I2C_Mem_Write(dev->hi2c, EMC230x_HALAddress(dev), reg,
                                 I2C_MEMADD_SIZE_8BIT, &value, 1U,
                                 EMC230x_GetTimeout(dev));

  if (hal_status != HAL_OK) {
    return EMC230X_COMM_ERROR;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_UpdateReg(EMC230x_Handle_t *dev, uint8_t reg,
                                   uint8_t mask, uint8_t value) {
  EMC230x_Status_t status;
  uint8_t current;

  status = EMC230x_ReadReg(dev, reg, &current);
  if (status != EMC230X_OK) {
    return status;
  }

  current = (uint8_t)((current & (uint8_t)(~mask)) | (value & mask));

  return EMC230x_WriteReg(dev, reg, current);
}

EMC230x_Status_t EMC230x_ReadBlock(EMC230x_Handle_t *dev, uint8_t start_reg,
                                   uint8_t *buffer, uint16_t length) {
  HAL_StatusTypeDef hal_status;

  if (EMC230x_ValidateHandle(dev) != EMC230X_OK || buffer == NULL ||
      length == 0U) {
    return EMC230X_INVALID_PARAM;
  }

  hal_status = HAL_I2C_Mem_Read(dev->hi2c, EMC230x_HALAddress(dev), start_reg,
                                I2C_MEMADD_SIZE_8BIT, buffer, length,
                                EMC230x_GetTimeout(dev));

  if (hal_status != HAL_OK) {
    return EMC230X_COMM_ERROR;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_WriteBlock(EMC230x_Handle_t *dev, uint8_t start_reg,
                                    const uint8_t *buffer, uint16_t length) {
  HAL_StatusTypeDef hal_status;

  if (EMC230x_ValidateHandle(dev) != EMC230X_OK || buffer == NULL ||
      length == 0U) {
    return EMC230X_INVALID_PARAM;
  }

  hal_status = HAL_I2C_Mem_Write(dev->hi2c, EMC230x_HALAddress(dev), start_reg,
                                 I2C_MEMADD_SIZE_8BIT, (uint8_t *)buffer,
                                 length, EMC230x_GetTimeout(dev));

  if (hal_status != HAL_OK) {
    return EMC230X_COMM_ERROR;
  }

  return EMC230X_OK;
}

/* -------------------------------------------------------------------------- */
/* Conversion helpers                                                         */
/* -------------------------------------------------------------------------- */

uint8_t EMC230x_DutyPercentToRaw(uint8_t duty_percent) {
  uint16_t raw;

  if (duty_percent >= 100U) {
    return 255U;
  }

  raw = (uint16_t)(((uint16_t)duty_percent * 255U + 50U) / 100U);

  return (uint8_t)raw;
}

uint8_t EMC230x_DutyRawToPercent(uint8_t duty_raw) {
  uint16_t percent;

  percent = (uint16_t)(((uint16_t)duty_raw * 100U + 127U) / 255U);

  if (percent > 100U) {
    percent = 100U;
  }

  return (uint8_t)percent;
}

/* -------------------------------------------------------------------------- */
/* Register builders                                                          */
/* -------------------------------------------------------------------------- */

uint8_t EMC230x_BuildConfigRegister(const EMC230x_GlobalConfig_t *config) {
  uint8_t reg = 0U;

  if (config == NULL) {
    return reg;
  }

  if (config->alert_masked) {
    reg |= EMC230X_CONFIG_MASK_ALERT;
  }

  if (config->smbus_timeout_disabled) {
    reg |= EMC230X_CONFIG_DIS_TO;
  }

  if (config->watchdog_continuous) {
    reg |= EMC230X_CONFIG_WD_EN;
  }

  if (config->clk_output_enabled) {
    reg |= EMC230X_CONFIG_DRECK;
  }

  if (config->external_clock_enabled) {
    reg |= EMC230X_CONFIG_USECK;
  }

  return reg;
}

void EMC230x_ParseConfigRegister(uint8_t reg_value,
                                 EMC230x_GlobalConfig_t *config) {
  if (config == NULL) {
    return;
  }

  config->alert_masked = ((reg_value & EMC230X_CONFIG_MASK_ALERT) != 0U);
  config->smbus_timeout_disabled = ((reg_value & EMC230X_CONFIG_DIS_TO) != 0U);
  config->watchdog_continuous = ((reg_value & EMC230X_CONFIG_WD_EN) != 0U);
  config->clk_output_enabled = ((reg_value & EMC230X_CONFIG_DRECK) != 0U);
  config->external_clock_enabled = ((reg_value & EMC230X_CONFIG_USECK) != 0U);
}

uint8_t EMC230x_BuildFanConfig1(bool fsc_enable, EMC230x_Range_t range,
                                EMC230x_TachEdges_t edges,
                                EMC230x_UpdateTime_t update_time) {
  uint8_t reg = 0U;

  if (fsc_enable) {
    reg |= EMC230X_FAN_CFG1_ENAG;
  }

  reg |= EMC230X_PREP_FIELD((uint8_t)range, EMC230X_FAN_CFG1_RANGE_SHIFT,
                            EMC230X_FAN_CFG1_RANGE_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)edges, EMC230X_FAN_CFG1_EDGES_SHIFT,
                            EMC230X_FAN_CFG1_EDGES_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)update_time, EMC230X_FAN_CFG1_UPDATE_SHIFT,
                            EMC230X_FAN_CFG1_UPDATE_MASK);

  return reg;
}

uint8_t EMC230x_BuildFanConfig2(bool ramp_enable, bool glitch_filter_enable,
                                EMC230x_Derivative_t derivative,
                                EMC230x_ErrorWindow_t error_window) {
  uint8_t reg = 0U;

  if (ramp_enable) {
    reg |= EMC230X_FAN_CFG2_ENRC;
  }

  if (glitch_filter_enable) {
    reg |= EMC230X_FAN_CFG2_GHEN;
  }

  reg |= EMC230X_PREP_FIELD((uint8_t)derivative, EMC230X_FAN_CFG2_DPT_SHIFT,
                            EMC230X_FAN_CFG2_DPT_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)error_window, EMC230X_FAN_CFG2_ERG_SHIFT,
                            EMC230X_FAN_CFG2_ERG_MASK);

  return reg;
}

uint8_t EMC230x_BuildGainRegister(EMC230x_Gain_t kp, EMC230x_Gain_t ki,
                                  EMC230x_Gain_t kd) {
  uint8_t reg = 0U;

  reg |= EMC230X_PREP_FIELD((uint8_t)kd, EMC230X_GAIN_D_SHIFT,
                            EMC230X_GAIN_D_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)ki, EMC230X_GAIN_I_SHIFT,
                            EMC230X_GAIN_I_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)kp, EMC230X_GAIN_P_SHIFT,
                            EMC230X_GAIN_P_MASK);

  return reg;
}

uint8_t EMC230x_BuildSpinRegister(EMC230x_DriveFailCount_t drive_fail_count,
                                  bool no_kick, EMC230x_SpinLevel_t level,
                                  EMC230x_SpinTime_t time) {
  uint8_t reg = 0U;

  reg |= EMC230X_PREP_FIELD((uint8_t)drive_fail_count, EMC230X_SPIN_DFC_SHIFT,
                            EMC230X_SPIN_DFC_MASK);

  if (no_kick) {
    reg |= EMC230X_SPIN_NO_KICK;
  }

  reg |= EMC230X_PREP_FIELD((uint8_t)level, EMC230X_SPIN_LEVEL_SHIFT,
                            EMC230X_SPIN_LEVEL_MASK);

  reg |= EMC230X_PREP_FIELD((uint8_t)time, EMC230X_SPIN_TIME_SHIFT,
                            EMC230X_SPIN_TIME_MASK);

  return reg;
}

/* -------------------------------------------------------------------------- */
/* 13-bit tach helpers                                                        */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ReadTach13(EMC230x_Handle_t *dev, uint8_t high_reg,
                                    uint8_t low_reg, uint16_t *count) {
  EMC230x_Status_t status;
  uint8_t high;
  uint8_t low;

  if (count == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ReadReg(dev, high_reg, &high);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, low_reg, &low);
  if (status != EMC230X_OK) {
    return status;
  }

  *count = EMC230X_DECODE_TACH(high, low);

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_WriteTach13(EMC230x_Handle_t *dev, uint8_t low_reg,
                                     uint8_t high_reg, uint16_t count) {
  EMC230x_Status_t status;
  uint8_t low;
  uint8_t high;

  if (count > EMC230X_TACH_COUNT_MAX) {
    count = EMC230X_TACH_COUNT_MAX;
  }

  low = EMC230X_ENCODE_TACH_LOW(count);
  high = EMC230X_ENCODE_TACH_HIGH(count);

  /*
   * Datasheet lists low byte first, high byte second for target registers.
   * Write low then high to match the register order.
   */
  status = EMC230x_WriteReg(dev, low_reg, low);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_WriteReg(dev, high_reg, high);
}

/* -------------------------------------------------------------------------- */
/* Fan bit helpers                                                            */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetFanBit(EMC230x_Handle_t *dev, uint8_t reg,
                                   EMC230x_Fan_t fan, bool enable) {
  EMC230x_Status_t status;
  uint8_t mask;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  mask = EMC230x_FanToMask(fan);

  if (enable) {
    return EMC230x_UpdateReg(dev, reg, mask, mask);
  }

  return EMC230x_UpdateReg(dev, reg, mask, 0U);
}

/* -------------------------------------------------------------------------- */
/* Software lock helpers                                                      */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_LockSoftwareRegisters(EMC230x_Handle_t *dev) {
  return EMC230x_WriteReg(dev, EMC230X_REG_SOFTWARE_LOCK,
                          EMC230X_SOFTWARE_LOCK_BIT);
}

EMC230x_Status_t EMC230x_UnlockSoftwareRegisters(EMC230x_Handle_t *dev) {
  /*
   * Datasheet says software lock is cleared by power cycle.
   * This function writes 0 for API symmetry, but if the chip is already
   * locked, the write may not unlock it.
   */
  return EMC230x_WriteReg(dev, EMC230X_REG_SOFTWARE_LOCK, 0U);
}
