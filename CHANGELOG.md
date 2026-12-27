# Changelog

All notable project changes are recorded here.

## Advanced upgrade — 2026-12-27

### Added
- HC-SR04 front obstacle check before forward movement.
- Optional two-IR-sensor line-following mode (`A` command).
- Python dependency list in `requirements.txt`.
- Project overview and hardware/software test checklist in `docs/`.
- `.gitignore` and MIT license.

### Improved
- Python voice controller now continuously listens instead of processing only one phrase.
- Configurable Bluetooth serial port through `ROBOT_PORT`.
- Better handling for unknown speech, unavailable speech service, serial connection errors and program exit.
- Arduino motor-control functions are separated for easier maintenance.
- README now documents features, pin map, setup, commands, limitations and future roadmap.

### Important notes
- HC-SR04 and IR features require the matching sensors to be physically connected and calibrated.
- DHT11, MPU6050, camera vision, GPS, wheel encoders and cloud dashboard are future work, not part of this release.
- The voice interface uses online speech recognition; it is not an on-device LLM.