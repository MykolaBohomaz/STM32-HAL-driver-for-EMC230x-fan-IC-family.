#include "EMC230x_Private.h"

/*
 * EMC230x_Control.c
 *
 * Responsibilities:
 *   - Direct PWM duty control
 *   - FSC mode enable/disable
 *   - RPM target programming
 *   - Per-fan PWM configuration
 *   - Per-fan spin-up/ramp/FSC tuning registers
 *
 * This file should not directly call STM32 HAL.
 * All register access goes through EMC230x_RegAccess.c helpers.
 */

/* -------------------------------------------------------------------------- */
/* Local helpers                                                              */
/* -------------------------------------------------------------------------- */

static EMC230x_Status_t EMC230x_GetPwmBaseRegisterAndShift(EMC230x_Fan_t fan,
                                                           uint8_t *reg,
                                                           uint8_t *shift) {
  if (reg == NULL || shift == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  switch (fan) {
  case EMC230X_FAN_1:
    *reg = EMC230X_REG_PWM_BASE_FREQ_123;
    *shift = EMC230X_PWM_BASE_FAN1_SHIFT;
    return EMC230X_OK;

  case EMC230X_FAN_2:
    *reg = EMC230X_REG_PWM_BASE_FREQ_123;
    *shift = EMC230X_PWM_BASE_FAN2_SHIFT;
    return EMC230X_OK;

  case EMC230X_FAN_3:
    *reg = EMC230X_REG_PWM_BASE_FREQ_123;
    *shift = EMC230X_PWM_BASE_FAN3_SHIFT;
    return EMC230X_OK;

  case EMC230X_FAN_4:
    *reg = EMC230X_REG_PWM_BASE_FREQ_45;
    *shift = EMC230X_PWM_BASE_FAN4_SHIFT;
    return EMC230X_OK;

  case EMC230X_FAN_5:
    *reg = EMC230X_REG_PWM_BASE_FREQ_45;
    *shift = EMC230X_PWM_BASE_FAN5_SHIFT;
    return EMC230X_OK;

  default:
    return EMC230X_INVALID_PARAM;
  }
}

static bool EMC230x_IsEnum2BitValid(uint8_t value) { return value <= 3U; }

static bool EMC230x_IsEnum3BitValid(uint8_t value) { return value <= 7U; }

/* -------------------------------------------------------------------------- */
/* Per-fan mode                                                               */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetMode(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                 EMC230x_Mode_t mode) {
  EMC230x_Status_t status;
  uint8_t value;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  switch (mode) {
  case EMC230X_MODE_DIRECT:
    value = 0U;
    break;

  case EMC230X_MODE_FSC:
    value = EMC230X_FAN_CFG1_ENAG;
    break;

  default:
    return EMC230X_INVALID_PARAM;
  }

  return EMC230x_UpdateReg(dev, EMC230x_fan_regs[fan].config1,
                           EMC230X_FAN_CFG1_ENAG, value);
}

/* -------------------------------------------------------------------------- */
/* PWM configuration                                                          */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetPwmConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      const EMC230x_PwmConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t fan_mask;
  uint8_t base_reg;
  uint8_t base_shift;
  uint8_t base_mask;
  uint8_t base_value;
  uint8_t divider;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (config->output_type != EMC230X_PWM_OUTPUT_OPEN_DRAIN &&
      config->output_type != EMC230X_PWM_OUTPUT_PUSH_PULL) {
    return EMC230X_INVALID_PARAM;
  }

  if (config->polarity != EMC230X_PWM_POLARITY_NORMAL &&
      config->polarity != EMC230X_PWM_POLARITY_INVERTED) {
    return EMC230X_INVALID_PARAM;
  }

  if (!EMC230x_IsEnum2BitValid((uint8_t)config->base_frequency)) {
    return EMC230X_INVALID_PARAM;
  }

  /*
   * Datasheet: PWM divide value 0x00 or 0x01 is decoded as divide-by-1.
   * We store 1 instead of 0 to keep readback less confusing.
   */
  divider = config->frequency_divider;
  if (divider == 0U) {
    divider = 1U;
  }

  fan_mask = EMC230x_FanToMask(fan);

  /*
   * PWM output config:
   *   bit = 0 means open-drain
   *   bit = 1 means push-pull
   */
  status = EMC230x_UpdateReg(
      dev, EMC230X_REG_PWM_OUTPUT_CONFIG, fan_mask,
      (config->output_type == EMC230X_PWM_OUTPUT_PUSH_PULL) ? fan_mask : 0U);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * PWM polarity config:
   *   bit = 0 means normal polarity
   *   bit = 1 means inverted polarity
   */
  status = EMC230x_UpdateReg(
      dev, EMC230X_REG_PWM_POLARITY_CONFIG, fan_mask,
      (config->polarity == EMC230X_PWM_POLARITY_INVERTED) ? fan_mask : 0U);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_GetPwmBaseRegisterAndShift(fan, &base_reg, &base_shift);
  if (status != EMC230X_OK) {
    return status;
  }

  base_mask = (uint8_t)(EMC230X_PWM_BASE_MASK << base_shift);
  base_value =
      (uint8_t)(((uint8_t)config->base_frequency & EMC230X_PWM_BASE_MASK)
                << base_shift);

  status = EMC230x_UpdateReg(dev, base_reg, base_mask, base_value);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].pwm_divide, divider);
}

EMC230x_Status_t EMC230x_GetPwmConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      EMC230x_PwmConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t fan_mask;
  uint8_t output_reg;
  uint8_t polarity_reg;
  uint8_t base_reg;
  uint8_t base_shift;
  uint8_t base_value;
  uint8_t divider;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  fan_mask = EMC230x_FanToMask(fan);

  status = EMC230x_ReadReg(dev, EMC230X_REG_PWM_OUTPUT_CONFIG, &output_reg);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_PWM_POLARITY_CONFIG, &polarity_reg);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_GetPwmBaseRegisterAndShift(fan, &base_reg, &base_shift);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, base_reg, &base_value);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].pwm_divide, &divider);
  if (status != EMC230X_OK) {
    return status;
  }

  config->output_type = ((output_reg & fan_mask) != 0U)
                            ? EMC230X_PWM_OUTPUT_PUSH_PULL
                            : EMC230X_PWM_OUTPUT_OPEN_DRAIN;

  config->polarity = ((polarity_reg & fan_mask) != 0U)
                         ? EMC230X_PWM_POLARITY_INVERTED
                         : EMC230X_PWM_POLARITY_NORMAL;

  config->base_frequency = (EMC230x_PwmBaseFreq_t)((base_value >> base_shift) &
                                                   EMC230X_PWM_BASE_MASK);

  /*
   * Datasheet says 0 and 1 are both decoded as divide-by-1.
   */
  config->frequency_divider = (divider == 0U) ? 1U : divider;

  return EMC230X_OK;
}

/* -------------------------------------------------------------------------- */
/* Direct duty control                                                        */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetDutyRaw(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t duty_raw) {
  EMC230x_Status_t status;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Direct Setting mode is required for writes to Fan Drive Setting
   * to directly control PWM. In FSC mode, this register is read-only.
   */
  status = EMC230x_SetMode(dev, fan, EMC230X_MODE_DIRECT);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].setting, duty_raw);
}

EMC230x_Status_t EMC230x_SetDutyPercent(EMC230x_Handle_t *dev,
                                        EMC230x_Fan_t fan,
                                        uint8_t duty_percent) {
  EMC230x_Status_t status;
  uint8_t raw;
  uint8_t polarity_reg;
  uint8_t fan_mask;

  if (duty_percent > 100U) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  raw = EMC230x_DutyPercentToRaw(duty_percent);

  status = EMC230x_ReadReg(dev, EMC230X_REG_PWM_POLARITY_CONFIG, &polarity_reg);
  if (status != EMC230X_OK) {
    return status;
  }

  fan_mask = EMC230x_FanToMask(fan);

  if ((polarity_reg & fan_mask) != 0U) {
    raw = (uint8_t)(255U - raw);
  }

  return EMC230x_SetDutyRaw(dev, fan, raw);
}

EMC230x_Status_t EMC230x_GetDutyRaw(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t *duty_raw) {
  EMC230x_Status_t status;

  if (duty_raw == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Datasheet: this register reports current fan driver setting regardless
   * of mode. In FSC mode, value may not equal the last value written.
   */
  return EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].setting, duty_raw);
}

EMC230x_Status_t EMC230x_GetDutyPercent(EMC230x_Handle_t *dev,
                                        EMC230x_Fan_t fan,
                                        uint8_t *duty_percent) {
  EMC230x_Status_t status;
  uint8_t raw;
  uint8_t polarity_reg;
  uint8_t fan_mask;

  if (duty_percent == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_GetDutyRaw(dev, fan, &raw);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_PWM_POLARITY_CONFIG, &polarity_reg);
  if (status != EMC230X_OK) {
    return status;
  }

  fan_mask = EMC230x_FanToMask(fan);

  if ((polarity_reg & fan_mask) != 0U) {
    raw = (uint8_t)(255U - raw);
  }

  *duty_percent = EMC230x_DutyRawToPercent(raw);

  return EMC230X_OK;
}
/* -------------------------------------------------------------------------- */
/* FSC / RPM target control                                                   */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetTachTargetCount(EMC230x_Handle_t *dev,
                                            EMC230x_Fan_t fan,
                                            uint16_t tach_count) {
  EMC230x_Status_t status;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (tach_count > EMC230X_TACH_COUNT_MAX) {
    return EMC230X_INVALID_PARAM;
  }

  return EMC230x_WriteTach13(dev, EMC230x_fan_regs[fan].tach_target_low,
                             EMC230x_fan_regs[fan].tach_target_high,
                             tach_count);
}

EMC230x_Status_t EMC230x_GetTachTargetCount(EMC230x_Handle_t *dev,
                                            EMC230x_Fan_t fan,
                                            uint16_t *tach_count) {
  EMC230x_Status_t status;

  if (tach_count == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_ReadTach13(dev, EMC230x_fan_regs[fan].tach_target_high,
                            EMC230x_fan_regs[fan].tach_target_low, tach_count);
}

EMC230x_Status_t EMC230x_SetRPM(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                uint16_t rpm) {
  EMC230x_Status_t status;
  uint16_t tach_count;
  EMC230x_TachEdges_t edges;
  EMC230x_Range_t range;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Public behavior:
   *   RPM = 0 means disable the fan while staying in FSC mode.
   */
  if (rpm == 0U) {
    return EMC230x_DisableFanInFscMode(dev, fan);
  }

  /*
   * Read the actual tach configuration currently programmed into the chip.
   * This avoids using compile-time defaults that may no longer match the
   * real EDGES/RANGE settings.
   */
  status = EMC230x_ReadFanTachConfig(dev, fan, &edges, &range);
  if (status != EMC230X_OK) {
    return status;
  }

  tach_count = EMC230x_RpmToTachCount(rpm, edges, range);

  if (tach_count == 0U || tach_count > EMC230X_TACH_COUNT_MAX) {
    return EMC230X_INVALID_PARAM;
  }

  /*
   * Optional safety check:
   * If conversion saturates to max count, the requested RPM may be below
   * the measurable/control range for the selected RANGE setting.
   */
  if (tach_count == EMC230X_TACH_COUNT_MAX) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_SetTachTargetCount(dev, fan, tach_count);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_SetMode(dev, fan, EMC230X_MODE_FSC);
}
EMC230x_Status_t EMC230x_DisableFanInFscMode(EMC230x_Handle_t *dev,
                                             EMC230x_Fan_t fan) {
  EMC230x_Status_t status;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Datasheet describes disabling the fan driver in FSC mode by setting
   * the target tach count to the disable value.
   */
  status = EMC230x_SetTachTargetCount(dev, fan, EMC230X_TACH_TARGET_DISABLE);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_SetMode(dev, fan, EMC230X_MODE_FSC);
}

/* -------------------------------------------------------------------------- */
/* FSC support configuration                                                  */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetMinimumDrivePercent(EMC230x_Handle_t *dev,
                                                EMC230x_Fan_t fan,
                                                uint8_t duty_percent) {
  EMC230x_Status_t status;
  uint8_t raw;

  if (duty_percent > 100U) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  raw = EMC230x_DutyPercentToRaw(duty_percent);

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].min_drive, raw);
}

EMC230x_Status_t EMC230x_SetValidTachCount(EMC230x_Handle_t *dev,
                                           EMC230x_Fan_t fan,
                                           uint16_t tach_count) {
  EMC230x_Status_t status;
  uint8_t valid_tach;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (tach_count > EMC230X_TACH_COUNT_MAX) {
    return EMC230X_INVALID_PARAM;
  }

  /*
   * Valid Tach Count register stores the upper 8 bits of the 13-bit count.
   * The low 5 tach bits are not stored in this register.
   */
  valid_tach = EMC230X_ENCODE_TACH_HIGH(tach_count);

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].valid_tach, valid_tach);
}

EMC230x_Status_t EMC230x_SetTachConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       const EMC230x_TachConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t current_config1;
  uint8_t current_config2;
  bool fsc_enabled;
  uint8_t new_config1;
  uint8_t new_config2;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (!EMC230x_IsEnum2BitValid((uint8_t)config->edges) ||
      !EMC230x_IsEnum2BitValid((uint8_t)config->range) ||
      !EMC230x_IsEnum3BitValid((uint8_t)config->update_time)) {
    return EMC230X_INVALID_PARAM;
  }

  status =
      EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].config1, &current_config1);
  if (status != EMC230X_OK) {
    return status;
  }

  status =
      EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].config2, &current_config2);
  if (status != EMC230X_OK) {
    return status;
  }

  fsc_enabled = ((current_config1 & EMC230X_FAN_CFG1_ENAG) != 0U);

  new_config1 = EMC230x_BuildFanConfig1(fsc_enabled, config->range,
                                        config->edges, config->update_time);

  /*
   * Preserve derivative/error/ramp bits in Config2, only update GHEN.
   */
  new_config2 = current_config2;
  if (config->glitch_filter_enabled) {
    new_config2 |= EMC230X_FAN_CFG2_GHEN;
  } else {
    new_config2 &= (uint8_t)(~EMC230X_FAN_CFG2_GHEN);
  }

  status = EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].config1, new_config1);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].config2, new_config2);
}

EMC230x_Status_t EMC230x_SetSpinConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       const EMC230x_SpinConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t spin_reg;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (!EMC230x_IsEnum2BitValid((uint8_t)config->drive_fail_count) ||
      !EMC230x_IsEnum3BitValid((uint8_t)config->level) ||
      !EMC230x_IsEnum2BitValid((uint8_t)config->time)) {
    return EMC230X_INVALID_PARAM;
  }

  spin_reg = EMC230x_BuildSpinRegister(
      config->drive_fail_count, config->no_kick, config->level, config->time);

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].spinup, spin_reg);
}

EMC230x_Status_t EMC230x_SetFscTuning(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      const EMC230x_FscTuning_t *tuning) {
  EMC230x_Status_t status;
  uint8_t current_config2;
  uint8_t new_config2;
  uint8_t gain_reg;

  if (tuning == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  if (!EMC230x_IsEnum2BitValid((uint8_t)tuning->proportional) ||
      !EMC230x_IsEnum2BitValid((uint8_t)tuning->integral) ||
      !EMC230x_IsEnum2BitValid((uint8_t)tuning->derivative) ||
      !EMC230x_IsEnum2BitValid((uint8_t)tuning->derivative_option) ||
      !EMC230x_IsEnum2BitValid((uint8_t)tuning->error_window)) {
    return EMC230X_INVALID_PARAM;
  }

  status =
      EMC230x_ReadReg(dev, EMC230x_fan_regs[fan].config2, &current_config2);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Preserve ENRC and GHEN. Update only DPT and ERG fields.
   */
  new_config2 = current_config2;
  new_config2 &=
      (uint8_t)(~(EMC230X_FAN_CFG2_DPT_MASK | EMC230X_FAN_CFG2_ERG_MASK));

  new_config2 |=
      EMC230X_PREP_FIELD((uint8_t)tuning->derivative_option,
                         EMC230X_FAN_CFG2_DPT_SHIFT, EMC230X_FAN_CFG2_DPT_MASK);

  new_config2 |=
      EMC230X_PREP_FIELD((uint8_t)tuning->error_window,
                         EMC230X_FAN_CFG2_ERG_SHIFT, EMC230X_FAN_CFG2_ERG_MASK);

  status = EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].config2, new_config2);
  if (status != EMC230X_OK) {
    return status;
  }

  gain_reg = EMC230x_BuildGainRegister(tuning->proportional, tuning->integral,
                                       tuning->derivative);

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].gain, gain_reg);
}

EMC230x_Status_t EMC230x_SetMaxStep(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t max_step) {
  EMC230x_Status_t status;

  status = EMC230x_ValidateFan(dev, fan);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Max Step is a limited-width register field in this driver.
   */
  max_step &= EMC230X_MAX_STEP_MASK;

  return EMC230x_WriteReg(dev, EMC230x_fan_regs[fan].max_step, max_step);
}
