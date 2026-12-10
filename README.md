# LPC2148-Based Smart Kitchen Safety Monitoring and Alert System

An Embedded-C project for the **LPC2148** microcontroller. The supplied implementation monitors LM35 temperature and MQ2 gas-sensor inputs, displays RTC and sensor information on a 16×2 LCD, and drives LED/buzzer alerts when configured thresholds are exceeded.

> **Scope note:** The project brief describes event-history logging with RTC timestamps and periodic event display. Those functions are not present in the supplied C source files, so they are documented as planned rather than implemented.

## Implemented functionality

- Samples two analog channels using the LPC2148 ADC.
- Reads an LM35 temperature sensor and an MQ2 gas sensor.
- Alternates the LCD between RTC time/date and live sensor readings.
- Drives separate temperature and gas LEDs plus a shared buzzer when thresholds are exceeded.
- Provides alarm acknowledgement using SW2; alarm conditions are re-armed when readings return below their thresholds.
- Uses SW1 configured as EINT0 to request entry into a password-protected edit mode.
- Uses a 4×4 keypad to edit RTC time/date and LM35/MQ2 thresholds.
- Displays access-denied/locked messages after repeated incorrect password entries.

## Hardware listed in the project brief

- LPC2148 microcontroller board
- 16×2 LCD
- 4×4 matrix keypad
- LM35 temperature sensor
- MQ2 gas sensor
- LEDs, buzzer and switches
- USB-UART converter / DB-9 cable

Confirm the actual wiring against the pin definitions in `include/all_defines.h` and the hardware used.

## Repository structure

```text
.
├── include/
│   ├── all_defines.h
│   ├── all_func.h
│   ├── lcd_commands.h
│   └── types.h
├── src/
│   ├── all_func.c
│   ├── edit_mode.c
│   ├── keypad_func.c
│   ├── lcd_func.c
│   └── main.c
└── LPC2148-Smart-Kitchen-Safety-Repo.zip
```

The original ZIP archive is retained. The extracted source files are also included individually for easier browsing.

## Software and build

The project brief specifies **Embedded C** and **Flash Magic**. The source includes `lpc21xx.h`, so use an LPC214x-compatible toolchain/device-support package.

1. Create an LPC2148 project in your supported embedded-C IDE.
2. Add all five `.c` files from `src/`.
3. Add `include/` to the compiler's header search paths.
4. Ensure the LPC2148 device header, startup code and linker configuration are supplied by the toolchain.
5. Build for the correct target and program the board using the appropriate workflow (the brief names Flash Magic).

No IDE project file, startup file, linker script or verified build command was supplied. A reproducible build has therefore not been confirmed.

## Default configuration

| Setting | Value |
|---|---:|
| LM35 threshold | 30 |
| MQ2 threshold | 300 |
| Edit-mode password | 1599 |
| Failed attempts before lockout | 3 |
| Lockout delay | 15 seconds |

These values are defined in `include/all_defines.h`. Threshold edits are held in RAM by the current implementation and are not saved to non-volatile memory. The password is hard-coded; change it before any real deployment.

## Known gaps and limitations

- **Event history is not implemented:** the brief specifies capturing the latest threshold-crossing sensor, value and RTC timestamp, then showing it periodically. The supplied C files do not implement this.
- **Password change is not implemented:** the current edit menu supports time, date, LM35 threshold, MQ2 threshold and exit only.
- **Gas units are not calibrated:** the program displays the raw 10-bit ADC reading followed by `ppm`. That raw count is not a measured concentration in ppm.
- **RTC startup values:** `main.c` initializes time and date registers to zero. Set valid values through edit mode after startup.
- **Hardware validation is required:** sensor calibration, threshold selection, pin wiring and alarm behavior must be tested on the actual board.

This is an educational embedded project, not a certified fire or gas safety device. It must not replace certified alarms or standard kitchen safety practices.

## Source map

| File | Purpose |
|---|---|
| `src/main.c` | Initialization, monitoring loop, alarm logic and LCD screen switching |
| `src/all_func.c` | ADC, RTC, password, EINT0, configuration, delay and indicator functions |
| `src/edit_mode.c` | Keypad edit menu for time/date and sensor thresholds |
| `src/keypad_func.c` | 4×4 keypad scanning and numeric input |
| `src/lcd_func.c` | LCD command/data interface and display helpers |
| `include/all_defines.h` | Pin assignments, ADC/RTC constants, defaults and password |
| `include/all_func.h` | Function declarations |
| `include/lcd_commands.h` | LCD command constants |
| `include/types.h` | Integer and floating-point type aliases |

## Possible next improvements

- Implement and test the event-history/timestamp feature from the brief.
- Calibrate the MQ2 sensor and convert readings using a validated method before displaying concentration units.
- Persist edited settings across power cycles.
- Add password-change support and test the lockout behavior.
- Add a wiring diagram, board photos, test cases/results and a verified IDE project.

## License

No license was supplied with the project files. Add one only after confirming the right to publish the source under the selected terms.
