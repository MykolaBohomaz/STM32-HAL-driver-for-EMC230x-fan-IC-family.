# Known Limitations

This document lists current limitations for `v0.1.0-beta`.

## STM32 HAL I2C backend only

The driver currently uses:

```c
HAL_I2C_Mem_Read()
HAL_I2C_Mem_Write()
```

It is not yet portable to Arduino, ESP-IDF, Zephyr, Linux `i2c-dev`, RP2040 SDK, or other platforms without modifying the register-access layer.

Planned future improvement:

```text
Add a generic bus backend interface with user-provided read/write callbacks.
```

## Full SMBus ARA support is not implemented

The EMC230x devices support SMBus Alert behavior, but this driver does not yet implement the full Alert Response Address / ARA workflow.

Current supported workflow:

```text
Application polls faults with EMC230x_GetFaults()
or
ALERT GPIO interrupt occurs, then application calls EMC230x_GetFaults()
```

Not yet supported:

```text
Host sends SMBus Alert Response Address
Device responds with its address
Driver identifies alerting device automatically
```

## Hardware validation is still in progress

The register map supports:

```text
EMC2301
EMC2302
EMC2303
EMC2305
```

However, not all variants may have been tested on physical hardware yet.

Treat this release as a beta driver until your target hardware has been validated.

## Tach configuration and SetRPM interaction

`EMC230x_SetRPM()` reads the current fan tach configuration before calculating the tach target.

However, if you change tach `EDGES` or `RANGE` after setting an RPM target, call `EMC230x_SetRPM()` again.

Example:

```c
EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 3000);

/* Later you change tach config */
EMC230x_SetTachConfig(&fanctl, EMC230X_FAN_1, &tach_cfg);

/* Re-apply RPM target after changing EDGES/RANGE */
EMC230x_SetRPM(&fanctl, EMC230X_FAN_1, 3000);
```

## Fault/status registers may clear on read

The EMC230x fault/status registers have read-to-clear behavior.

This means helper calls like:

```c
EMC230x_IsFanStalled(...)
EMC230x_IsFanSpinFailed(...)
EMC230x_IsDriveFailed(...)
```

may clear latched fault bits when the underlying condition is no longer present.

Recommended approach:

```c
EMC230x_Faults_t faults;
EMC230x_GetFaults(&fanctl, &faults);
```

Read all faults together and then process the result.

## Software lock is not exposed as a normal public feature

The device has a software-lock register. The driver contains internal helpers, but this feature is intentionally not emphasized in the public API because locking configuration registers can confuse users during development.

A future release may add a clearly documented public function such as:

```c
EMC230x_LockConfigUntilPowerCycle(...)
```

## No automatic RPM range selection yet

The user currently configures tach range manually through `EMC230x_SetTachConfig()`.

A future release may add:

```c
EMC230x_SetRPMAutoRange(...)
```

or a helper that selects range based on expected min/max RPM.
