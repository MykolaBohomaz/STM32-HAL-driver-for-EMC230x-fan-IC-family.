#ifndef EMC230X_PRIVATE_H_
#define EMC230X_PRIVATE_H_

#include "EMC230x.h"
#include "EMC230x_Bits.h"
#include "EMC230x_Regs.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  uint8_t setting;
  uint8_t pwm_divide;
  uint8_t config1;
  uint8_t config2;
  uint8_t gain;
  uint8_t spinup;
  uint8_t max_step;
  uint8_t min_drive;
  uint8_t valid_tach;
  uint8_t drive_fail_low;
  uint8_t drive_fail_high;
  uint8_t tach_target_low;
  uint8_t tach_target_high;
  uint8_t tach_read_high;
  uint8_t tach_read_low;
} EMC230x_FanRegs_t;

/* -------------------------------------------------------------------------- */
/* Shared fan register map                                                    */
/* -------------------------------------------------------------------------- */

extern const EMC230x_FanRegs_t EMC230x_fan_regs[EMC230X_MAX_FANS];

/* -------------------------------------------------------------------------- */
/* Validation helpers                                                         */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ValidateHandle(const EMC230x_Handle_t *dev);

EMC230x_Status_t EMC230x_ValidateFan(const EMC230x_Handle_t *dev,
                                     EMC230x_Fan_t fan);

uint8_t EMC230x_DeviceToFanCount(EMC230x_Device_t device);

EMC230x_Device_t EMC230x_ProductIdToDevice(uint8_t product_id);

uint8_t EMC230x_FanToMask(EMC230x_Fan_t fan);

/* -------------------------------------------------------------------------- */
/* Low-level register access                                                  */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ReadReg(EMC230x_Handle_t *dev, uint8_t reg,
                                 uint8_t *value);

EMC230x_Status_t EMC230x_WriteReg(EMC230x_Handle_t *dev, uint8_t reg,
                                  uint8_t value);

EMC230x_Status_t EMC230x_UpdateReg(EMC230x_Handle_t *dev, uint8_t reg,
                                   uint8_t mask, uint8_t value);

EMC230x_Status_t EMC230x_ReadBlock(EMC230x_Handle_t *dev, uint8_t start_reg,
                                   uint8_t *buffer, uint16_t length);

EMC230x_Status_t EMC230x_WriteBlock(EMC230x_Handle_t *dev, uint8_t start_reg,
                                    const uint8_t *buffer, uint16_t length);

/* -------------------------------------------------------------------------- */
/* Internal conversion helpers                                                */
/* -------------------------------------------------------------------------- */

uint8_t EMC230x_DutyPercentToRaw(uint8_t duty_percent);

uint8_t EMC230x_DutyRawToPercent(uint8_t duty_raw);

EMC230x_Status_t EMC230x_ReadFanTachConfig(EMC230x_Handle_t *dev,
                                           EMC230x_Fan_t fan,
                                           EMC230x_TachEdges_t *edges,
                                           EMC230x_Range_t *range);

uint8_t EMC230x_BuildConfigRegister(const EMC230x_GlobalConfig_t *config);

void EMC230x_ParseConfigRegister(uint8_t reg_value,
                                 EMC230x_GlobalConfig_t *config);

uint8_t EMC230x_BuildFanConfig1(bool fsc_enable, EMC230x_Range_t range,
                                EMC230x_TachEdges_t edges,
                                EMC230x_UpdateTime_t update_time);

uint8_t EMC230x_BuildFanConfig2(bool ramp_enable, bool glitch_filter_enable,
                                EMC230x_Derivative_t derivative,
                                EMC230x_ErrorWindow_t error_window);

uint8_t EMC230x_BuildGainRegister(EMC230x_Gain_t kp, EMC230x_Gain_t ki,
                                  EMC230x_Gain_t kd);

uint8_t EMC230x_BuildSpinRegister(EMC230x_DriveFailCount_t drive_fail_count,
                                  bool no_kick, EMC230x_SpinLevel_t level,
                                  EMC230x_SpinTime_t time);

/* -------------------------------------------------------------------------- */
/* Internal register helpers                                                  */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_ReadTach13(EMC230x_Handle_t *dev, uint8_t high_reg,
                                    uint8_t low_reg, uint16_t *count);

EMC230x_Status_t EMC230x_WriteTach13(EMC230x_Handle_t *dev, uint8_t low_reg,
                                     uint8_t high_reg, uint16_t count);

EMC230x_Status_t EMC230x_SetFanBit(EMC230x_Handle_t *dev, uint8_t reg,
                                   EMC230x_Fan_t fan, bool enable);

/* -------------------------------------------------------------------------- */
/* Optional lock helpers                                                      */
/* -------------------------------------------------------------------------- */

EMC230x_Status_t EMC230x_LockSoftwareRegisters(EMC230x_Handle_t *dev);

EMC230x_Status_t EMC230x_UnlockSoftwareRegisters(EMC230x_Handle_t *dev);

#ifdef __cplusplus
}
#endif

#endif /* EMC230X_PRIVATE_H_ */
