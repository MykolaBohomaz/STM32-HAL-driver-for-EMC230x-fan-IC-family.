# EMC230x STM32 HAL Driver

STM32 HAL driver for the **Microchip EMC2301 / EMC2302 / EMC2303 / EMC2305** RPM-based PWM fan controller family.

> **Status:** `v0.1.0-beta`  
> This driver is ready for STM32 HAL integration and hardware bring-up, but hardware validation across all EMC230x variants is still in progress.

## Supported devices

| Device  | Fan channels | Driver support |
| ------- | -----------: | -------------- |
| EMC2301 |            1 | Supported      |
| EMC2302 |            2 | Supported      |
| EMC2303 |            3 | Supported      |
| EMC2305 |            5 | Supported      |

## Current backend

This release uses **STM32 HAL I2C**:

```c
HAL_I2C_Mem_Read()
HAL_I2C_Mem_Write()
```

The EMC230x family is SMBus-compatible, but this driver currently uses STM32 HAL I2C memory transactions for register access.

## Features

| Feature                            | Status              |
| ---------------------------------- | ------------------- |
| Device detection                   | Supported           |
| Direct PWM duty control            | Supported           |
| Closed-loop RPM/FSC control        | Supported           |
| Tach count readback                | Supported           |
| RPM readback                       | Supported           |
| PWM output type config             | Supported           |
| PWM polarity config                | Supported           |
| PWM base frequency/divider config  | Supported           |
| Spin-up configuration              | Supported           |
| Minimum drive setting              | Supported           |
| Max step / ramp-related setting    | Supported           |
| PID/FSC tuning                     | Supported           |
| Fan stall fault readback           | Supported           |
| Spin-up failure readback           | Supported           |
| Drive failure readback             | Supported           |
| Watchdog status readback           | Supported           |
| SMBus Alert Response Address / ARA | Not implemented yet |
| Portable non-STM32 backend         | Not implemented yet |

## Repository structure

```text
EMC230x_STM32_HAL_Driver/
├── EMC230x_Driver/
│   ├── Inc/
│   │   ├── EMC230x.h
│   │   ├── EMC230x_Config.h
│   │   ├── EMC230x_Regs.h
│   │   ├── EMC230x_Bits.h
│   │   └── EMC230x_Private.h
│   └── Src/
│       ├── EMC230x.c
│       ├── EMC230x_RegAccess.c
│       ├── EMC230x_Control.c
│       ├── EMC230x_Tach.c
│       └── EMC230x_Diagnostics.c
├── examples/
│   ├── basic_direct_pwm.c
│   ├── closed_loop_rpm.c
│   └── fault_readback.c
├── docs/
│   ├── wiring.md
│   └── limitations.md
├── README.md
├── LICENSE
├── CHANGELOG.md
└── .gitignore
```

## Installation in STM32CubeIDE

1. Copy `EMC230x_Driver/` into your STM32 project.
2. Add the include path:

```text
EMC230x_Driver/Inc
```

3. Make sure these source files are compiled:

```text
EMC230x_Driver/Src/EMC230x.c
EMC230x_Driver/Src/EMC230x_RegAccess.c
EMC230x_Driver/Src/EMC230x_Control.c
EMC230x_Driver/Src/EMC230x_Tach.c
EMC230x_Driver/Src/EMC230x_Diagnostics.c
```

4. Include only the public API in your application code:

```c
#include "EMC230x.h"
```

Application code should not include `EMC230x_Private.h`, `EMC230x_Regs.h`, or `EMC230x_Bits.h`.

## Basic usage

```c
#include "EMC230x.h"

extern I2C_HandleTypeDef hi2c1;

static EMC230x_Handle_t fanctl = {
    .hi2c = &hi2c1,
    .address_7bit = 0x2E,
    .device = EMC230X_DEVICE_2303,
    .fan_count = 3,
    .timeout_ms = EMC230X_DEFAULT_TIMEOUT_MS
};

void app_main(void)
{
    EMC230x_Status_t status;
    uint16_t rpm = 0;

    status = EMC230x_Init(&fanctl);
    if (status != EMC230X_OK) {
        return;
    }

    EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 40);
    EMC230x_GetRPM(&fanctl, EMC230X_FAN_1, &rpm);
}
```

## Direct PWM control

Direct PWM mode is the recommended first test during hardware bring-up:

```c
EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 30);
HAL_Delay(3000);

EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 70);
HAL_Delay(3000);

EMC230x_SetDutyPercent(&fanctl, EMC230X_FAN_1, 0);
```

## Closed-loop RPM control

Closed-loop RPM control uses the EMC230x Fan Speed Control algorithm:

```c
EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 3000);

uint16_t rpm = 0;
EMC230x_GetRPM(&fanctl, EMC230X_FAN_1, &rpm);
```

To stop a fan while staying in FSC mode:

```c
EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 0);
```

## Fault monitoring

```c
EMC230x_Faults_t faults;

if (EMC230x_GetFaults(&fanctl, &faults) == EMC230X_OK) {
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
        /* Fan 1 could not reach target speed */
    }
}
```

Fault/status registers are read-to-clear according to device behavior, so prefer reading all faults together with `EMC230x_GetFaults()`.

## Hardware wiring summary

For a standard 4-wire PWM fan:

```text
Fan GND       -> System GND
Fan +12V      -> Steady +12V supply
Fan TACH      -> EMC230x TACHx input with pull-up to 3.3V
Fan PWM input -> EMC230x PWMx output
```

See [`docs/wiring.md`](docs/wiring.md) for more detail.

## I2C address notes

For EMC2303 and EMC2305, the `ADDR_SEL` resistor selects the 7-bit SMBus/I2C address.

| ADDR_SEL resistor | 7-bit address |
| ----------------: | ------------: |
|            4.7 kΩ |        `0x2E` |
|            6.8 kΩ |        `0x2F` |
|             10 kΩ |        `0x2C` |
|             15 kΩ |        `0x2D` |
|             22 kΩ |        `0x4C` |
|             33 kΩ |        `0x4D` |

## Known limitations

See [`docs/limitations.md`](docs/limitations.md).

## Versioning

Current version:

```text
v0.1.0-beta
```

```

## License

This project is released under the MIT License. See [`LICENSE`](LICENSE).
```
