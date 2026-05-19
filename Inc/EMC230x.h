#ifndef EMC230X_H_
#define EMC230X_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "EMC230x_Config.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * Public EMC230x driver API.
 *
 * Supports:
 *   - EMC2301: 1 fan
 *   - EMC2302: 2 fans
 *   - EMC2303: 3 fans
 *   - EMC2305: 5 fans
 *
 * User-facing API uses:
 *   - fan number
 *   - duty percent
 *   - RPM
 *   - configuration structs
 *
 * User code should not manually use register addresses.
 */

#define EMC230X_MAX_FANS 5U

typedef enum {
  EMC230X_OK = 0,
  EMC230X_ERROR,
  EMC230X_INVALID_PARAM,
  EMC230X_COMM_ERROR,
  EMC230X_DEVICE_MISMATCH,
  EMC230X_UNSUPPORTED_DEVICE
} EMC230x_Status_t;

typedef enum {
  EMC230X_DEVICE_UNKNOWN = 0,
  EMC230X_DEVICE_2301 = 1,
  EMC230X_DEVICE_2302 = 2,
  EMC230X_DEVICE_2303 = 3,
  EMC230X_DEVICE_2305 = 5
} EMC230x_Device_t;

typedef enum {
  EMC230X_FAN_1 = 0,
  EMC230X_FAN_2,
  EMC230X_FAN_3,
  EMC230X_FAN_4,
  EMC230X_FAN_5
} EMC230x_Fan_t;

typedef enum { EMC230X_MODE_DIRECT = 0, EMC230X_MODE_FSC } EMC230x_Mode_t;

typedef enum {
  EMC230X_PWM_OUTPUT_OPEN_DRAIN = 0,
  EMC230X_PWM_OUTPUT_PUSH_PULL
} EMC230x_PwmOutputType_t;

typedef enum {
  EMC230X_PWM_POLARITY_NORMAL = 0,
  EMC230X_PWM_POLARITY_INVERTED
} EMC230x_PwmPolarity_t;

typedef enum {
  EMC230X_PWM_BASE_26000_HZ = 0,
  EMC230X_PWM_BASE_19531_HZ,
  EMC230X_PWM_BASE_4882_HZ,
  EMC230X_PWM_BASE_2441_HZ
} EMC230x_PwmBaseFreq_t;

typedef enum {
  EMC230X_UPDATE_100_MS = 0,
  EMC230X_UPDATE_200_MS,
  EMC230X_UPDATE_300_MS,
  EMC230X_UPDATE_400_MS,
  EMC230X_UPDATE_500_MS,
  EMC230X_UPDATE_800_MS,
  EMC230X_UPDATE_1200_MS,
  EMC230X_UPDATE_1600_MS
} EMC230x_UpdateTime_t;

typedef enum {
  EMC230X_EDGES_3 = 0,
  EMC230X_EDGES_5,
  EMC230X_EDGES_7,
  EMC230X_EDGES_9
} EMC230x_TachEdges_t;

typedef enum {
  EMC230X_RANGE_500_RPM = 0,
  EMC230X_RANGE_1000_RPM,
  EMC230X_RANGE_2000_RPM,
  EMC230X_RANGE_4000_RPM
} EMC230x_Range_t;

typedef enum {
  EMC230X_ERROR_WINDOW_0_RPM = 0,
  EMC230X_ERROR_WINDOW_50_RPM,
  EMC230X_ERROR_WINDOW_100_RPM,
  EMC230X_ERROR_WINDOW_200_RPM
} EMC230x_ErrorWindow_t;

typedef enum {
  EMC230X_DERIVATIVE_NONE = 0,
  EMC230X_DERIVATIVE_BASIC,
  EMC230X_DERIVATIVE_STEP,
  EMC230X_DERIVATIVE_BOTH
} EMC230x_Derivative_t;

typedef enum {
  EMC230X_GAIN_1X = 0,
  EMC230X_GAIN_2X,
  EMC230X_GAIN_4X,
  EMC230X_GAIN_8X
} EMC230x_Gain_t;

typedef enum {
  EMC230X_SPIN_LEVEL_30_PERCENT = 0,
  EMC230X_SPIN_LEVEL_35_PERCENT,
  EMC230X_SPIN_LEVEL_40_PERCENT,
  EMC230X_SPIN_LEVEL_45_PERCENT,
  EMC230X_SPIN_LEVEL_50_PERCENT,
  EMC230X_SPIN_LEVEL_55_PERCENT,
  EMC230X_SPIN_LEVEL_60_PERCENT,
  EMC230X_SPIN_LEVEL_65_PERCENT
} EMC230x_SpinLevel_t;

typedef enum {
  EMC230X_SPIN_TIME_250_MS = 0,
  EMC230X_SPIN_TIME_500_MS,
  EMC230X_SPIN_TIME_1_SEC,
  EMC230X_SPIN_TIME_2_SEC
} EMC230x_SpinTime_t;

typedef enum {
  EMC230X_DRIVE_FAIL_DISABLED = 0,
  EMC230X_DRIVE_FAIL_16_PERIODS,
  EMC230X_DRIVE_FAIL_32_PERIODS,
  EMC230X_DRIVE_FAIL_64_PERIODS
} EMC230x_DriveFailCount_t;

typedef struct {
  EMC230X_I2C_HANDLE_TYPE *hi2c;
  uint8_t address_7bit;
  EMC230x_Device_t device;
  uint8_t fan_count;
  uint32_t timeout_ms;
} EMC230x_Handle_t;

typedef struct {
  bool alert_masked;
  bool smbus_timeout_disabled;
  bool watchdog_continuous;
  bool clk_output_enabled;
  bool external_clock_enabled;
} EMC230x_GlobalConfig_t;

typedef struct {
  EMC230x_PwmOutputType_t output_type;
  EMC230x_PwmPolarity_t polarity;
  EMC230x_PwmBaseFreq_t base_frequency;
  uint8_t frequency_divider;
} EMC230x_PwmConfig_t;

typedef struct {
  EMC230x_UpdateTime_t update_time;
  EMC230x_TachEdges_t edges;
  EMC230x_Range_t range;
  bool glitch_filter_enabled;
} EMC230x_TachConfig_t;

typedef struct {
  EMC230x_SpinLevel_t level;
  EMC230x_SpinTime_t time;
  bool no_kick;
  EMC230x_DriveFailCount_t drive_fail_count;
} EMC230x_SpinConfig_t;

typedef struct {
  EMC230x_Gain_t proportional;
  EMC230x_Gain_t integral;
  EMC230x_Gain_t derivative;
  EMC230x_Derivative_t derivative_option;
  EMC230x_ErrorWindow_t error_window;
} EMC230x_FscTuning_t;

typedef struct {
  bool watchdog;
  bool fan_stall[EMC230X_MAX_FANS];
  bool fan_spin_fail[EMC230X_MAX_FANS];
  bool drive_fail[EMC230X_MAX_FANS];
} EMC230x_Faults_t;

typedef struct {
  uint8_t product_id;
  uint8_t manufacturer_id;
  uint8_t revision;
  EMC230x_Device_t detected_device;
} EMC230x_DeviceInfo_t;

/* -------------------------------------------------------------------------- */
/* Init / identity                                                            */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_Init(EMC230x_Handle_t *dev);

EMC230x_Status_t EMC230x_ReadDeviceInfo(EMC230x_Handle_t *dev,
                                        EMC230x_DeviceInfo_t *info);

EMC230x_Status_t EMC230x_DetectDevice(EMC230x_Handle_t *dev,
                                      EMC230x_Device_t *device);

/* -------------------------------------------------------------------------- */
/* Global configuration                                                       */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetGlobalConfig(EMC230x_Handle_t *dev,
                                         const EMC230x_GlobalConfig_t *config);

EMC230x_Status_t EMC230x_GetGlobalConfig(EMC230x_Handle_t *dev,
                                         EMC230x_GlobalConfig_t *config);

EMC230x_Status_t EMC230x_EnableAlert(EMC230x_Handle_t *dev, bool enable);

EMC230x_Status_t EMC230x_EnableContinuousWatchdog(EMC230x_Handle_t *dev,
                                                  bool enable);

/* -------------------------------------------------------------------------- */
/* Per-fan mode and PWM/direct control                                        */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetMode(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                 EMC230x_Mode_t mode);

EMC230x_Status_t EMC230x_SetPwmConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      const EMC230x_PwmConfig_t *config);

EMC230x_Status_t EMC230x_GetPwmConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      EMC230x_PwmConfig_t *config);

EMC230x_Status_t EMC230x_SetDutyRaw(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t duty_raw);

EMC230x_Status_t EMC230x_SetDutyPercent(EMC230x_Handle_t *dev,
                                        EMC230x_Fan_t fan,
                                        uint8_t duty_percent);

EMC230x_Status_t EMC230x_GetDutyRaw(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t *duty_raw);

EMC230x_Status_t EMC230x_GetDutyPercent(EMC230x_Handle_t *dev,
                                        EMC230x_Fan_t fan,
                                        uint8_t *duty_percent);

/* -------------------------------------------------------------------------- */
/* FSC / RPM control                                                          */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_SetRPM(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                uint16_t rpm);

EMC230x_Status_t EMC230x_DisableFanInFscMode(EMC230x_Handle_t *dev,
                                             EMC230x_Fan_t fan);

EMC230x_Status_t EMC230x_SetTachTargetCount(EMC230x_Handle_t *dev,
                                            EMC230x_Fan_t fan,
                                            uint16_t tach_count);

EMC230x_Status_t EMC230x_GetTachTargetCount(EMC230x_Handle_t *dev,
                                            EMC230x_Fan_t fan,
                                            uint16_t *tach_count);

EMC230x_Status_t EMC230x_SetMinimumDrivePercent(EMC230x_Handle_t *dev,
                                                EMC230x_Fan_t fan,
                                                uint8_t duty_percent);

EMC230x_Status_t EMC230x_SetValidTachCount(EMC230x_Handle_t *dev,
                                           EMC230x_Fan_t fan,
                                           uint16_t tach_count);

EMC230x_Status_t EMC230x_SetTachConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       const EMC230x_TachConfig_t *config);

EMC230x_Status_t EMC230x_SetSpinConfig(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       const EMC230x_SpinConfig_t *config);

EMC230x_Status_t EMC230x_SetFscTuning(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      const EMC230x_FscTuning_t *tuning);

EMC230x_Status_t EMC230x_SetMaxStep(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                    uint8_t max_step);

/* -------------------------------------------------------------------------- */
/* Tachometer / RPM readback                                                  */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_GetTachCount(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      uint16_t *tach_count);

EMC230x_Status_t EMC230x_GetRPM(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                uint16_t *rpm);

uint16_t EMC230x_RpmToTachCount(uint16_t rpm, EMC230x_TachEdges_t edges,
                                EMC230x_Range_t range);

uint16_t EMC230x_TachCountToRpm(uint16_t tach_count, EMC230x_TachEdges_t edges,
                                EMC230x_Range_t range);

/* -------------------------------------------------------------------------- */
/* Diagnostics                                                                */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_GetFaults(EMC230x_Handle_t *dev,
                                   EMC230x_Faults_t *faults);

EMC230x_Status_t EMC230x_ClearFaults(EMC230x_Handle_t *dev);

EMC230x_Status_t EMC230x_IsFanStalled(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                      bool *is_stalled);

EMC230x_Status_t EMC230x_IsFanSpinFailed(EMC230x_Handle_t *dev,
                                         EMC230x_Fan_t fan,
                                         bool *is_spin_failed);

EMC230x_Status_t EMC230x_IsDriveFailed(EMC230x_Handle_t *dev, EMC230x_Fan_t fan,
                                       bool *is_drive_failed);

#ifdef __cplusplus
}
#endif

#endif /* EMC230X_H_ */
