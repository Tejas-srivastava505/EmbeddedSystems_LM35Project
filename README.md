# LM35 Temperature Monitor

An LPC17xx embedded project that reads an LM35 temperature sensor, displays the temperature on a 16x2 LCD, and activates a buzzer when the temperature exceeds 40.0 degrees Celsius.

## Hardware connections

| Component signal | LPC17xx pin |
| --- | --- |
| LM35 output | P0.25 (ADC0.2) |
| Buzzer control | P2.0 |
| LCD RS | P0.19 |
| LCD EN | P0.20 |
| LCD D4-D7 | P0.15-P0.18 |

The LCD uses a 4-bit interface through the CNC connector. The temperature calculation assumes a 3.3 V ADC reference and an LM35 output of 10 mV per degree Celsius.

## Files

- `project.c`: ADC setup, temperature conversion, LCD status, and buzzer control.
- `LCD.h`: LCD initialization, commands, data writes, and software delays.

## Building and running

1. Create a project for your LPC17xx device in a compatible embedded C toolchain.
2. Add `project.c` and make `LCD.h` available to the compiler.
3. Include the device's CMSIS headers, startup code, system implementation, and linker configuration. These are not included in this repository.
4. Build and flash the firmware, then connect the hardware using the pin mapping above.

The LCD shows the temperature with one decimal place. At temperatures above 40.0 degrees Celsius, the second row displays `WARNING: HIGH!` and the buzzer output goes high. Otherwise, it displays `Status: NORMAL` and the buzzer output stays low.

Change `TEMP_THRESHOLD` in `project.c` to adjust the alarm threshold; its value is in tenths of a degree Celsius (`400U` means 40.0 degrees Celsius).
