#include "EMC230x_Private.h"

/*
 * EMC230x.c
 *
 * Responsibilities:
 *   - Public init
 *   - Public identity detection
 *   - Public global configuration
 *
 * This file should coordinate initialization, but it should not contain
 * low-level HAL calls directly. All register access goes through
 * EMC230x_RegAccess.c.
 */

/* -------------------------------------------------------------------------- */
/* Local helpers                                                              */
/* -------------------------------------------------------------------------- */

static EMC230x_GlobalConfig_t EMC230x_DefaultGlobalConfig(void) {
  EMC230x_GlobalConfig_t config;

#if EMC230X_CFG_ALERT_ENABLE
  config.alert_masked = false;
#else
  config.alert_masked = true;
#endif

#if EMC230X_CFG_SMBUS_TIMEOUT_DISABLE
  config.smbus_timeout_disabled = true;
#else
  config.smbus_timeout_disabled = false;
#endif

#if EMC230X_CFG_WATCHDOG_CONTINUOUS
  config.watchdog_continuous = true;
#else
  config.watchdog_continuous = false;
#endif

#if EMC230X_CFG_CLK_OUTPUT_ENABLE
  config.clk_output_enabled = true;
#else
  config.clk_output_enabled = false;
#endif

#if EMC230X_CFG_USE_EXTERNAL_CLOCK
  config.external_clock_enabled = true;
#else
  config.external_clock_enabled = false;
#endif

  return config;
}

static bool EMC230x_IsSupportedDevice(EMC230x_Device_t device) {
  return (device == EMC230X_DEVICE_2301 || device == EMC230X_DEVICE_2302 ||
          device == EMC230X_DEVICE_2303 || device == EMC230X_DEVICE_2305);
}

/* -------------------------------------------------------------------------- */
/* Public init / identity                                                     */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_Init(EMC230x_Handle_t *dev) {
  EMC230x_Status_t status;
  EMC230x_Device_t detected_device;
  EMC230x_GlobalConfig_t default_config;
  uint8_t expected_fan_count;

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  if (dev->timeout_ms == 0U) {
    dev->timeout_ms = EMC230X_DEFAULT_TIMEOUT_MS;
  }

  /*
   * If the application did not set a device, use the configured default.
   */
  if (dev->device == EMC230X_DEVICE_UNKNOWN) {
    dev->device = EMC230X_DEFAULT_DEVICE;
  }

  if (!EMC230x_IsSupportedDevice(dev->device)) {
    return EMC230X_UNSUPPORTED_DEVICE;
  }

  expected_fan_count = EMC230x_DeviceToFanCount(dev->device);
  if (expected_fan_count == 0U) {
    return EMC230X_UNSUPPORTED_DEVICE;
  }

  /*
   * If the user left fan_count empty, fill it from selected device.
   * If the user supplied fan_count, make sure it does not exceed the device.
   */
  if (dev->fan_count == 0U) {
    dev->fan_count = expected_fan_count;
  } else if (dev->fan_count > expected_fan_count ||
             dev->fan_count > EMC230X_MAX_FANS) {
    return EMC230X_INVALID_PARAM;
  }

#if EMC230X_CFG_VERIFY_PRODUCT_ID
  status = EMC230x_DetectDevice(dev, &detected_device);
  if (status != EMC230X_OK) {
    return status;
  }

  if (detected_device != dev->device) {
    return EMC230X_DEVICE_MISMATCH;
  }
#endif

  /*
   * Apply global default config.
   *
   * Important:
   * CONFIG is software-lockable. Do not lock software registers before this.
   */
  default_config = EMC230x_DefaultGlobalConfig();

  status = EMC230x_SetGlobalConfig(dev, &default_config);
  if (status != EMC230X_OK) {
    return status;
  }

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_ReadDeviceInfo(EMC230x_Handle_t *dev,
                                        EMC230x_DeviceInfo_t *info) {
  EMC230x_Status_t status;

  if (info == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_PRODUCT_ID, &info->product_id);
  if (status != EMC230X_OK) {
    return status;
  }

  status =
      EMC230x_ReadReg(dev, EMC230X_REG_MANUFACTURER_ID, &info->manufacturer_id);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_REVISION, &info->revision);
  if (status != EMC230X_OK) {
    return status;
  }

  info->detected_device = EMC230x_ProductIdToDevice(info->product_id);

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_DetectDevice(EMC230x_Handle_t *dev,
                                      EMC230x_Device_t *device) {
  EMC230x_Status_t status;
  EMC230x_DeviceInfo_t info;

  if (device == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ReadDeviceInfo(dev, &info);
  if (status != EMC230X_OK) {
    return status;
  }

  if (info.manufacturer_id != EMC230X_MANUFACTURER_ID_MICROCHIP) {
    *device = EMC230X_DEVICE_UNKNOWN;
    return EMC230X_DEVICE_MISMATCH;
  }

  if (!EMC230x_IsSupportedDevice(info.detected_device)) {
    *device = EMC230X_DEVICE_UNKNOWN;
    return EMC230X_UNSUPPORTED_DEVICE;
  }

  *device = info.detected_device;

  return EMC230X_OK;
}

/* -------------------------------------------------------------------------- */
/* Public global configuration                                                */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetGlobalConfig(EMC230x_Handle_t *dev,
                                         const EMC230x_GlobalConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t reg_value;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Do not allow contradictory clock settings.
   *
   * DRECK means the chip drives CLK as output.
   * USECK means the chip uses CLK as an external clock input.
   * Those should not both be true.
   */
  if (config->clk_output_enabled && config->external_clock_enabled) {
    return EMC230X_INVALID_PARAM;
  }

  reg_value = EMC230x_BuildConfigRegister(config);

  return EMC230x_WriteReg(dev, EMC230X_REG_CONFIG, reg_value);
}

EMC230x_Status_t EMC230x_GetGlobalConfig(EMC230x_Handle_t *dev,
                                         EMC230x_GlobalConfig_t *config) {
  EMC230x_Status_t status;
  uint8_t reg_value;

  if (config == NULL) {
    return EMC230X_INVALID_PARAM;
  }

  status = EMC230x_ValidateHandle(dev);
  if (status != EMC230X_OK) {
    return status;
  }

  status = EMC230x_ReadReg(dev, EMC230X_REG_CONFIG, &reg_value);
  if (status != EMC230X_OK) {
    return status;
  }

  EMC230x_ParseConfigRegister(reg_value, config);

  return EMC230X_OK;
}

EMC230x_Status_t EMC230x_EnableAlert(EMC230x_Handle_t *dev, bool enable) {
  EMC230x_Status_t status;
  EMC230x_GlobalConfig_t config;

  status = EMC230x_GetGlobalConfig(dev, &config);
  if (status != EMC230X_OK) {
    return status;
  }

  /*
   * Datasheet CONFIG.MASK:
   *   1 = ALERT masked
   *   0 = ALERT unmasked
   *
   * Public API uses enable=true to mean ALERT is allowed.
   */
  config.alert_masked = !enable;

  return EMC230x_SetGlobalConfig(dev, &config);
}

EMC230x_Status_t EMC230x_EnableContinuousWatchdog(EMC230x_Handle_t *dev,
                                                  bool enable) {
  EMC230x_Status_t status;
  EMC230x_GlobalConfig_t config;

  status = EMC230x_GetGlobalConfig(dev, &config);
  if (status != EMC230X_OK) {
    return status;
  }

  config.watchdog_continuous = enable;

  return EMC230x_SetGlobalConfig(dev, &config);
}
