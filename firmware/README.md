# Ember manual ESP32 firmware

This is the V7.6 bench controller from the Ember build. It serves a local Wi-Fi dashboard, accepts manual jog commands, drives the two wheel channels and controls the pan, lift and auxiliary servo outputs.

## Build and test

The sketch compiles for the ESP32 Arduino core 3.3.11 using the `esp32:esp32:esp32` board target. Copy [LocalConfig.example.h](DualServoBench/LocalConfig.example.h) to `DualServoBench/LocalConfig.h` and replace the example access-point password. Git ignores the local config.

```bash
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/DualServoBench
bash firmware/tests/run.sh
```

[ManualControl.h](DualServoBench/ManualControl.h) handles command order, the 500 ms lease and requested servo positions. [Dashboard.h](DualServoBench/Dashboard.h) contains the browser controls. The other headers and host tests retain earlier bench logic from the same project. These tests run without an ESP32 and cover command handling, wheel direction, timers and servo profiles.

## Bench bring-up

I checked the wheel direction with the rover lifted and used a multimeter to see whether a PWM input on the driver changed when I held a dashboard command. This let me trace the command path before handing navigation back to the team. The firmware clears wheel motion when the command lease expires. The servos hold their last requested position, so handle the arm separately before removing power.

This is the manual bench controller. Confirm pin assignments, polarity and power wiring on your build before enabling the motors. Servo position values are pulse commands. The tests do not measure arm angle or verify autonomous outdoor leaf pickup.

[Hardware and software case study](https://matthewsakhno.com/ember-wildfire-rover/) · [Engineering report](../docs/engineering-report.pdf)
