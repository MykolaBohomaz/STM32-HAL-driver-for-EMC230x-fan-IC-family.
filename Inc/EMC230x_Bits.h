#ifndef EMC230X_BITS_H_
#define EMC230X_BITS_H_

#include <stdint.h>

/* -------------------------------------------------------------------------- */
/* Generic helpers                                                            */
/* -------------------------------------------------------------------------- */

#define EMC230X_BIT(n) ((uint8_t)(1U << (n)))
#define EMC230X_FIELD_MASK(width) ((uint8_t)((1U << (width)) - 1U))
#define EMC230X_PREP_FIELD(value, shift, mask)                                 \
  ((uint8_t)(((uint8_t)(value) << (shift)) & (mask)))

#define EMC230X_GET_FIELD(reg, shift, mask)                                    \
  ((uint8_t)(((reg) & (mask)) >> (shift)))

/* -------------------------------------------------------------------------- */
/* CONFIG register: 0x20                                                      */
/* -------------------------------------------------------------------------- */

#define EMC230X_CONFIG_MASK_ALERT EMC230X_BIT(7)
#define EMC230X_CONFIG_DIS_TO EMC230X_BIT(6)
#define EMC230X_CONFIG_WD_EN EMC230X_BIT(5)
#define EMC230X_CONFIG_DRECK EMC230X_BIT(1)
#define EMC230X_CONFIG_USECK EMC230X_BIT(0)

/* -------------------------------------------------------------------------- */
/* FAN STATUS register: 0x24                                                  */
/* -------------------------------------------------------------------------- */

#define EMC230X_FAN_STATUS_WATCH EMC230X_BIT(7)
#define EMC230X_FAN_STATUS_DVFAIL EMC230X_BIT(2)
#define EMC230X_FAN_STATUS_FNSPIN EMC230X_BIT(1)
#define EMC230X_FAN_STATUS_FNSTL EMC230X_BIT(0)

/* -------------------------------------------------------------------------- */
/* Fan status bit masks: 0x25, 0x26, 0x27                                     */
/* -------------------------------------------------------------------------- */

#define EMC230X_FAN_STATUS_FAN1 EMC230X_BIT(0)
#define EMC230X_FAN_STATUS_FAN2 EMC230X_BIT(1)
#define EMC230X_FAN_STATUS_FAN3 EMC230X_BIT(2)
#define EMC230X_FAN_STATUS_FAN4 EMC230X_BIT(3)
#define EMC230X_FAN_STATUS_FAN5 EMC230X_BIT(4)

#define EMC230X_FAN_MASK_ALL 0x1FU

/* -------------------------------------------------------------------------- */
/* FAN INTERRUPT ENABLE register: 0x29                                        */
/* -------------------------------------------------------------------------- */

#define EMC230X_INT_EN_FAN1 EMC230X_BIT(0)
#define EMC230X_INT_EN_FAN2 EMC230X_BIT(1)
#define EMC230X_INT_EN_FAN3 EMC230X_BIT(2)
#define EMC230X_INT_EN_FAN4 EMC230X_BIT(3)
#define EMC230X_INT_EN_FAN5 EMC230X_BIT(4)

/* -------------------------------------------------------------------------- */
/* PWM polarity/output config registers                                       */
/* -------------------------------------------------------------------------- */

#define EMC230X_PWM_FAN1_BIT EMC230X_BIT(0)
#define EMC230X_PWM_FAN2_BIT EMC230X_BIT(1)
#define EMC230X_PWM_FAN3_BIT EMC230X_BIT(2)
#define EMC230X_PWM_FAN4_BIT EMC230X_BIT(3)
#define EMC230X_PWM_FAN5_BIT EMC230X_BIT(4)

/* -------------------------------------------------------------------------- */
/* PWM base frequency registers                                               */
/* Each fan uses two bits. */
/* For fan 1/2/3: register 0x2D */
/* For fan 4/5:   register 0x2C */
/* -------------------------------------------------------------------------- */

#define EMC230X_PWM_BASE_MASK 0x03U

#define EMC230X_PWM_BASE_FAN1_SHIFT 0U
#define EMC230X_PWM_BASE_FAN2_SHIFT 2U
#define EMC230X_PWM_BASE_FAN3_SHIFT 4U
#define EMC230X_PWM_BASE_FAN4_SHIFT 0U
#define EMC230X_PWM_BASE_FAN5_SHIFT 2U

/* -------------------------------------------------------------------------- */
/* FAN CONFIG 1 registers: 0x32, 0x42, 0x52, 0x62, 0x72 */
/* -------------------------------------------------------------------------- */

#define EMC230X_FAN_CFG1_ENAG EMC230X_BIT(7)

#define EMC230X_FAN_CFG1_RANGE_SHIFT 5U
#define EMC230X_FAN_CFG1_RANGE_MASK 0x60U

#define EMC230X_FAN_CFG1_EDGES_SHIFT 3U
#define EMC230X_FAN_CFG1_EDGES_MASK 0x18U

#define EMC230X_FAN_CFG1_UPDATE_SHIFT 0U
#define EMC230X_FAN_CFG1_UPDATE_MASK 0x07U

/* -------------------------------------------------------------------------- */
/* FAN CONFIG 2 registers: 0x33, 0x43, 0x53, 0x63, 0x73 */
/* -------------------------------------------------------------------------- */

#define EMC230X_FAN_CFG2_ENRC EMC230X_BIT(6)
#define EMC230X_FAN_CFG2_GHEN EMC230X_BIT(5)

#define EMC230X_FAN_CFG2_DPT_SHIFT 3U
#define EMC230X_FAN_CFG2_DPT_MASK 0x18U

#define EMC230X_FAN_CFG2_ERG_SHIFT 1U
#define EMC230X_FAN_CFG2_ERG_MASK 0x06U

/* -------------------------------------------------------------------------- */
/* PID GAIN registers: 0x35, 0x45, 0x55, 0x65, 0x75 */
/* -------------------------------------------------------------------------- */

#define EMC230X_GAIN_D_SHIFT 4U
#define EMC230X_GAIN_D_MASK 0x30U

#define EMC230X_GAIN_I_SHIFT 2U
#define EMC230X_GAIN_I_MASK 0x0CU

#define EMC230X_GAIN_P_SHIFT 0U
#define EMC230X_GAIN_P_MASK 0x03U

/* -------------------------------------------------------------------------- */
/* SPIN UP CONFIG registers: 0x36, 0x46, 0x56, 0x66, 0x76 */
/* -------------------------------------------------------------------------- */

#define EMC230X_SPIN_DFC_SHIFT 6U
#define EMC230X_SPIN_DFC_MASK 0xC0U

#define EMC230X_SPIN_NO_KICK EMC230X_BIT(5)

#define EMC230X_SPIN_LEVEL_SHIFT 2U
#define EMC230X_SPIN_LEVEL_MASK 0x1CU

#define EMC230X_SPIN_TIME_SHIFT 0U
#define EMC230X_SPIN_TIME_MASK 0x03U

/* -------------------------------------------------------------------------- */
/* Max step / minimum drive / PWM duty                                        */
/* -------------------------------------------------------------------------- */

#define EMC230X_MAX_STEP_MASK 0x3FU

/* -------------------------------------------------------------------------- */
/* TACH 13-bit storage                                                        */
/* EMC230x tach registers use bits [12:5] in high byte and [4:0] in low byte. */
/* Low byte value is left-aligned into bits [7:3]. */
/* -------------------------------------------------------------------------- */

#define EMC230X_TACH_COUNT_MAX 0x1FFFU
#define EMC230X_TACH_TARGET_DISABLE 0x1FFFU

#define EMC230X_TACH_LOW_SHIFT 3U
#define EMC230X_TACH_LOW_MASK 0xF8U
#define EMC230X_TACH_LOW_COUNT_MASK 0x1FU

#define EMC230X_ENCODE_TACH_LOW(count)                                         \
  ((uint8_t)(((count) & EMC230X_TACH_LOW_COUNT_MASK) << EMC230X_TACH_LOW_SHIFT))

#define EMC230X_ENCODE_TACH_HIGH(count) ((uint8_t)(((count) >> 5U) & 0xFFU))

#define EMC230X_DECODE_TACH(high, low)                                         \
  ((uint16_t)((((uint16_t)(high)) << 5U) | (((uint16_t)(low) >> 3U) & 0x1FU)))

/* -------------------------------------------------------------------------- */
/* Software lock register                                                     */
/* -------------------------------------------------------------------------- */

#define EMC230X_SOFTWARE_LOCK_BIT EMC230X_BIT(0)

#endif /* EMC230X_BITS_H_ */
