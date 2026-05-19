#ifndef EMC230X_CONFIG_H_
#define EMC230X_CONFIG_H_

#include "stm32f3xx_hal.h"

/*
 * HAL handle type used by the driver.
 *
 * For the first clean implementation we use STM32 HAL I2C memory read/write.
 * The EMC230x is SMBus-compatible, but normal register access maps well to
 * HAL_I2C_Mem_Read / HAL_I2C_Mem_Write.
 *
 * Later, we can add an SMBus-specific backend without changing the public API.
 */
#define EMC230X_I2C_HANDLE_TYPE I2C_HandleTypeDef

/*
 * Default timeout for HAL I2C transactions.
 */
#define EMC230X_DEFAULT_TIMEOUT_MS 100U

/*
 * Device address format:
 * Store address as 7-bit address in the handle.
 * The low-level driver will shift it left for STM32 HAL.
 *
 * EMC2303/EMC2305 address depends on ADDR_SEL resistor.
 * Examples from datasheet:
 *   0b0101110 = 0x2E
 *   0b0101111 = 0x2F
 *   0b0101100 = 0x2C
 *   0b0101101 = 0x2D
 *   0b1001100 = 0x4C
 *   0b1001101 = 0x4D
 */
#define EMC230X_DEFAULT_ADDRESS_7BIT 0x2EU

/*
 * Select your default target device.
 */
#define EMC230X_DEFAULT_DEVICE EMC230X_DEVICE_2303

/*
 * Init behavior.
 * 1 = EMC230x_Init() reads Product ID and checks expected device.
 * 0 = EMC230x_Init() skips identity check.
 */
#define EMC230X_CFG_VERIFY_PRODUCT_ID 1U

/*
 * ALERT behavior.
 * Datasheet CONFIG.MASK:
 *   1 = ALERT masked
 *   0 = ALERT unmasked
 */
#define EMC230X_CFG_ALERT_ENABLE 1U

/*
 * SMBus timeout behavior.
 * Datasheet CONFIG.DIS_TO:
 *   1 = timeout disabled, more I2C-compatible
 *   0 = timeout enabled, stricter SMBus behavior
 */
#define EMC230X_CFG_SMBUS_TIMEOUT_DISABLE 1U

/*
 * Watchdog continuous mode.
 * Datasheet CONFIG.WD_EN:
 *   1 = watchdog runs continuously
 *   0 = watchdog only active after power-up
 */
#define EMC230X_CFG_WATCHDOG_CONTINUOUS 0U

/*
 * CLK pin output.
 * Datasheet CONFIG.DRECK:
 *   1 = CLK pin drives internal tach clock out
 *   0 = CLK pin acts as input
 */
#define EMC230X_CFG_CLK_OUTPUT_ENABLE 0U

/*
 * External tach clock.
 * Datasheet CONFIG.USECK:
 *   1 = use external clock on CLK pin
 *   0 = use internal oscillator
 */
#define EMC230X_CFG_USE_EXTERNAL_CLOCK 0U

/*
 * Default per-fan options.
 */
#define EMC230X_CFG_DEFAULT_PWM_OUTPUT_PUSH_PULL 0U
#define EMC230X_CFG_DEFAULT_PWM_POLARITY_INVERTED 0U
#define EMC230X_CFG_DEFAULT_PWM_BASE_FREQ EMC230X_PWM_BASE_26000_HZ
#define EMC230X_CFG_DEFAULT_PWM_DIVIDER 1U

/*
 * Default direct-mode duty.
 */
#define EMC230X_CFG_DEFAULT_DUTY_PERCENT 0U

/*
 * Default tach/FSC tuning.
 * Datasheet default update time is 400 ms.
 * Datasheet default spin level is 60%.
 * Datasheet default spin time is 500 ms.
 */
#define EMC230X_CFG_DEFAULT_UPDATE_TIME EMC230X_UPDATE_400_MS
#define EMC230X_CFG_DEFAULT_TACH_EDGES EMC230X_EDGES_5
#define EMC230X_CFG_DEFAULT_RANGE EMC230X_RANGE_500_RPM
#define EMC230X_CFG_DEFAULT_GLITCH_FILTER_ENABLE 0U

#define EMC230X_CFG_DEFAULT_SPIN_LEVEL EMC230X_SPIN_LEVEL_60_PERCENT
#define EMC230X_CFG_DEFAULT_SPIN_TIME EMC230X_SPIN_TIME_500_MS
#define EMC230X_CFG_DEFAULT_NO_KICK 0U
#define EMC230X_CFG_DEFAULT_DRIVE_FAIL_COUNT EMC230X_DRIVE_FAIL_DISABLED

#define EMC230X_CFG_DEFAULT_GAIN_P EMC230X_GAIN_4X
#define EMC230X_CFG_DEFAULT_GAIN_I EMC230X_GAIN_4X
#define EMC230X_CFG_DEFAULT_GAIN_D EMC230X_GAIN_4X
#define EMC230X_CFG_DEFAULT_DERIVATIVE EMC230X_DERIVATIVE_NONE
#define EMC230X_CFG_DEFAULT_ERROR_WINDOW EMC230X_ERROR_WINDOW_0_RPM

#define EMC230X_CFG_DEFAULT_MIN_DRIVE_PERCENT 40U
#define EMC230X_CFG_DEFAULT_MAX_STEP 0x10U

#endif /* EMC230X_CONFIG_H_ */
