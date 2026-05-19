# Changelog

## v0.1.0-beta

Initial public beta release.

### Added

- STM32 HAL I2C backend.
- Support for EMC2301, EMC2302, EMC2303, and EMC2305 register mapping.
- Public high-level API in `EMC230x.h`.
- Direct PWM duty control.
- Closed-loop RPM / FSC target control.
- Tach count readback.
- RPM readback.
- PWM output type, polarity, base frequency, and divider configuration.
- Spin-up configuration.
- Minimum drive setting.
- Max step / ramp-related setting.
- PID/FSC tuning.
- Fault readback for watchdog, stall, spin-up failure, and drive failure.
- Device detection using Product ID and Manufacturer ID.
- Example files:
  - `basic_direct_pwm.c`
  - `closed_loop_rpm.c`
  - `fault_readback.c`
- Documentation:
  - `docs/wiring.md`
  - `docs/limitations.md`

### Known limitations

- STM32 HAL I2C backend only.
- SMBus Alert Response Address / ARA is not implemented yet.
- Hardware validation across all EMC230x variants is still in progress.
