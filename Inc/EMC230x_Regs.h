#ifndef EMC230X_REGS_H_
#define EMC230X_REGS_H_

#include <stdint.h>

/* -------------------------------------------------------------------------- */
/* Global registers                                                           */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_CONFIG 0x20U
#define EMC230X_REG_FAN_STATUS 0x24U
#define EMC230X_REG_FAN_STALL_STATUS 0x25U
#define EMC230X_REG_FAN_SPIN_STATUS 0x26U
#define EMC230X_REG_DRIVE_FAIL_STATUS 0x27U
#define EMC230X_REG_FAN_INTERRUPT_ENABLE 0x29U
#define EMC230X_REG_PWM_POLARITY_CONFIG 0x2AU
#define EMC230X_REG_PWM_OUTPUT_CONFIG 0x2BU
#define EMC230X_REG_PWM_BASE_FREQ_45 0x2CU
#define EMC230X_REG_PWM_BASE_FREQ_123 0x2DU

/* -------------------------------------------------------------------------- */
/* Per-fan register block layout                                              */
/* -------------------------------------------------------------------------- */

#define EMC230X_FAN_BLOCK_SIZE 0x10U

#define EMC230X_FAN1_BASE 0x30U
#define EMC230X_FAN2_BASE 0x40U
#define EMC230X_FAN3_BASE 0x50U
#define EMC230X_FAN4_BASE 0x60U
#define EMC230X_FAN5_BASE 0x70U

#define EMC230X_FAN_REG_SETTING_OFFSET 0x00U
#define EMC230X_FAN_REG_PWM_DIVIDE_OFFSET 0x01U
#define EMC230X_FAN_REG_CONFIG1_OFFSET 0x02U
#define EMC230X_FAN_REG_CONFIG2_OFFSET 0x03U
#define EMC230X_FAN_REG_GAIN_OFFSET 0x05U
#define EMC230X_FAN_REG_SPINUP_OFFSET 0x06U
#define EMC230X_FAN_REG_MAX_STEP_OFFSET 0x07U
#define EMC230X_FAN_REG_MIN_DRIVE_OFFSET 0x08U
#define EMC230X_FAN_REG_VALID_TACH_OFFSET 0x09U
#define EMC230X_FAN_REG_DRIVE_FAIL_LOW_OFFSET 0x0AU
#define EMC230X_FAN_REG_DRIVE_FAIL_HIGH_OFFSET 0x0BU
#define EMC230X_FAN_REG_TACH_TARGET_LOW_OFFSET 0x0CU
#define EMC230X_FAN_REG_TACH_TARGET_HIGH_OFFSET 0x0DU
#define EMC230X_FAN_REG_TACH_READ_HIGH_OFFSET 0x0EU
#define EMC230X_FAN_REG_TACH_READ_LOW_OFFSET 0x0FU

#define EMC230X_FAN_REG(base, offset) ((uint8_t)((base) + (offset)))

/* -------------------------------------------------------------------------- */
/* Compatibility names: Fan 1                                                 */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_FAN1_SETTING 0x30U
#define EMC230X_REG_PWM1_DIVIDE 0x31U
#define EMC230X_REG_FAN1_CONFIG1 0x32U
#define EMC230X_REG_FAN1_CONFIG2 0x33U
#define EMC230X_REG_GAIN1 0x35U
#define EMC230X_REG_FAN1_SPINUP 0x36U
#define EMC230X_REG_FAN1_MAX_STEP 0x37U
#define EMC230X_REG_FAN1_MIN_DRIVE 0x38U
#define EMC230X_REG_FAN1_VALID_TACH 0x39U
#define EMC230X_REG_FAN1_DRIVE_FAIL_LOW 0x3AU
#define EMC230X_REG_FAN1_DRIVE_FAIL_HIGH 0x3BU
#define EMC230X_REG_TACH1_TARGET_LOW 0x3CU
#define EMC230X_REG_TACH1_TARGET_HIGH 0x3DU
#define EMC230X_REG_TACH1_READ_HIGH 0x3EU
#define EMC230X_REG_TACH1_READ_LOW 0x3FU

/* -------------------------------------------------------------------------- */
/* Compatibility names: Fan 2                                                 */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_FAN2_SETTING 0x40U
#define EMC230X_REG_PWM2_DIVIDE 0x41U
#define EMC230X_REG_FAN2_CONFIG1 0x42U
#define EMC230X_REG_FAN2_CONFIG2 0x43U
#define EMC230X_REG_GAIN2 0x45U
#define EMC230X_REG_FAN2_SPINUP 0x46U
#define EMC230X_REG_FAN2_MAX_STEP 0x47U
#define EMC230X_REG_FAN2_MIN_DRIVE 0x48U
#define EMC230X_REG_FAN2_VALID_TACH 0x49U
#define EMC230X_REG_FAN2_DRIVE_FAIL_LOW 0x4AU
#define EMC230X_REG_FAN2_DRIVE_FAIL_HIGH 0x4BU
#define EMC230X_REG_TACH2_TARGET_LOW 0x4CU
#define EMC230X_REG_TACH2_TARGET_HIGH 0x4DU
#define EMC230X_REG_TACH2_READ_HIGH 0x4EU
#define EMC230X_REG_TACH2_READ_LOW 0x4FU

/* -------------------------------------------------------------------------- */
/* Compatibility names: Fan 3                                                 */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_FAN3_SETTING 0x50U
#define EMC230X_REG_PWM3_DIVIDE 0x51U
#define EMC230X_REG_FAN3_CONFIG1 0x52U
#define EMC230X_REG_FAN3_CONFIG2 0x53U
#define EMC230X_REG_GAIN3 0x55U
#define EMC230X_REG_FAN3_SPINUP 0x56U
#define EMC230X_REG_FAN3_MAX_STEP 0x57U
#define EMC230X_REG_FAN3_MIN_DRIVE 0x58U
#define EMC230X_REG_FAN3_VALID_TACH 0x59U
#define EMC230X_REG_FAN3_DRIVE_FAIL_LOW 0x5AU
#define EMC230X_REG_FAN3_DRIVE_FAIL_HIGH 0x5BU
#define EMC230X_REG_TACH3_TARGET_LOW 0x5CU
#define EMC230X_REG_TACH3_TARGET_HIGH 0x5DU
#define EMC230X_REG_TACH3_READ_HIGH 0x5EU
#define EMC230X_REG_TACH3_READ_LOW 0x5FU

/* -------------------------------------------------------------------------- */
/* Compatibility names: Fan 4                                                 */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_FAN4_SETTING 0x60U
#define EMC230X_REG_PWM4_DIVIDE 0x61U
#define EMC230X_REG_FAN4_CONFIG1 0x62U
#define EMC230X_REG_FAN4_CONFIG2 0x63U
#define EMC230X_REG_GAIN4 0x65U
#define EMC230X_REG_FAN4_SPINUP 0x66U
#define EMC230X_REG_FAN4_MAX_STEP 0x67U
#define EMC230X_REG_FAN4_MIN_DRIVE 0x68U
#define EMC230X_REG_FAN4_VALID_TACH 0x69U
#define EMC230X_REG_FAN4_DRIVE_FAIL_LOW 0x6AU
#define EMC230X_REG_FAN4_DRIVE_FAIL_HIGH 0x6BU
#define EMC230X_REG_TACH4_TARGET_LOW 0x6CU
#define EMC230X_REG_TACH4_TARGET_HIGH 0x6DU
#define EMC230X_REG_TACH4_READ_HIGH 0x6EU
#define EMC230X_REG_TACH4_READ_LOW 0x6FU

/* -------------------------------------------------------------------------- */
/* Compatibility names: Fan 5                                                 */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_FAN5_SETTING 0x70U
#define EMC230X_REG_PWM5_DIVIDE 0x71U
#define EMC230X_REG_FAN5_CONFIG1 0x72U
#define EMC230X_REG_FAN5_CONFIG2 0x73U
#define EMC230X_REG_GAIN5 0x75U
#define EMC230X_REG_FAN5_SPINUP 0x76U
#define EMC230X_REG_FAN5_MAX_STEP 0x77U
#define EMC230X_REG_FAN5_MIN_DRIVE 0x78U
#define EMC230X_REG_FAN5_VALID_TACH 0x79U
#define EMC230X_REG_FAN5_DRIVE_FAIL_LOW 0x7AU
#define EMC230X_REG_FAN5_DRIVE_FAIL_HIGH 0x7BU
#define EMC230X_REG_TACH5_TARGET_LOW 0x7CU
#define EMC230X_REG_TACH5_TARGET_HIGH 0x7DU
#define EMC230X_REG_TACH5_READ_HIGH 0x7EU
#define EMC230X_REG_TACH5_READ_LOW 0x7FU

/* -------------------------------------------------------------------------- */
/* ID / lock registers                                                        */
/* -------------------------------------------------------------------------- */

#define EMC230X_REG_SOFTWARE_LOCK 0xEFU
#define EMC230X_REG_PRODUCT_FEATURES 0xFCU
#define EMC230X_REG_PRODUCT_ID 0xFDU
#define EMC230X_REG_MANUFACTURER_ID 0xFEU
#define EMC230X_REG_REVISION 0xFFU

#define EMC230X_PRODUCT_ID_2305 0x34U
#define EMC230X_PRODUCT_ID_2303 0x35U
#define EMC230X_PRODUCT_ID_2302 0x36U
#define EMC230X_PRODUCT_ID_2301 0x37U

#define EMC230X_MANUFACTURER_ID_MICROCHIP 0x5DU

#endif /* EMC230X_REGS_H_ */
