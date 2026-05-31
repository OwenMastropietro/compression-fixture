# Compression Fixture Testing

### Compiling

```sh
arduino-cli compile --fqbn arduino:avr:uno CompressionController
```

- [`CompressionController.ino`](./CompressionController/CompressionController.ino) - Satiates the demons.
- [`Controller.cpp`](./CompressionController/Controller.cpp) - Contains implementation.
- [`config.h`](./sketch_test/config.h) - Contains station configurations. Set the active station and spring rating here.
  For example, to compile for Station 1 with a spring rating of 75 lbs:

  ```cpp
  constexpr auto& ACTIVE_STATION = station1;
  constexpr Calibration ACTIVE_CALIBRATION = ACTIVE_STATION.sr75;
  ```
