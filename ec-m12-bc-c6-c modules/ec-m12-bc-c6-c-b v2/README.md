# NORVI EC-M12-BC-C6-C-B – Hardware Test Code

This example is a hardware test sketch for the **NORVI EC-M12-BC-C6-C-B**, an IP67-rated, battery-powered cellular IoT data logger built on the ultra-low-power **STM32L072CZT6** MCU. It checks the main on-board peripherals in one run: the RS485 interface, battery voltage monitoring, the microSD card, the SIM7070G cellular modem, the user LED, and the low-power shutdown mode.

> This sketch is intended only for initial testing and evaluation. It does not represent the final firmware.

## Features Tested

| Feature | Description |
| ------- | ----------- |
| RS485 interface | Transmits a test message and echoes any received data to the Serial Monitor |
| Battery monitoring | Battery voltage measured through a voltage divider on `PB1` |
| microSD card | SPI card initialization, card type and FAT16/FAT32 partition check |
| Cellular modem | SIM7070G power-up and AT command test (communication check and SIM status) |
| User LED | LED on `PB2` blinks in every loop cycle |
| Booster / sensor supply | Booster, SD card, RS485 and 3.3 V AUX power enable on `PA4` |
| Low power mode | Peripherals powered down, then MCU shutdown for 16 seconds, triggered by the `LP` command |
| GSM serial passthrough | Any other command typed in the Serial Monitor is forwarded to the modem |

## Hardware Requirements

- NORVI EC-M12-BC-C6-C-B
- USB-C cable (programming and serial debugging)
- ST-Link programmer (for uploading the exported binary through the SWD pins)
- RS485 device or USB-to-RS485 adapter (for the RS485 test)
- Active SIM card (for the cellular test)
- microSD card, formatted FAT16/FAT32 (for the SD card test)
- Antenna connected to the modem

### Before powering the device

- Check the battery polarity before inserting the batteries.
- Set the on-board **power source jumper** to the **USB** side while programming and testing, to save the battery.
- Set the **sensor supply selector switch (S2)** to **5 V** or **12 V** to match the connected sensor.
- Confirm the SIM card and microSD card are properly installed.
- Verify the RS485 wiring before applying power.

---

## Pin Configuration

| Function | Pin |
| -------- | --- |
| GSM power key | `PA1` |
| GSM TX (MCU) | `PA2` |
| GSM RX (MCU) | `PA3` |
| SD card MISO | `PA6` |
| SD card MOSI | `PA7` |
| SD card SCLK | `PA5` |
| SD card chip select | `PB0` |
| Battery voltage monitor | `PB1` |
| User LED | `PB2` |
| RS485 flow / direction control (FC) | `PB4` (Version 02 board) |
| RS485 TX | `PB6` |
| RS485 RX | `PB7` |
| Booster / SD card / RS485 / 3.3 V AUX enable | `PA4` |

> On Version 01 boards the RS485 FC pin is `PB5`. Change `#define FC PB4` to `PB5` for those boards.

### Device Settings

| Item | Value |
| ---- | ----- |
| Debug serial baud rate | 9600 |
| RS485 serial baud rate | 9600 |
| Modem serial baud rate | 9600 |
| ADC reference value | `ADC_VREF = 5.55` |
| ADC maximum count | `ADC_MAX = 1023.0` |
| Battery voltage divider factor | `DIVIDER = 2.0` |

---

## Software Requirements

- Arduino IDE
- **STM32 MCU based boards** package (install from the Boards Manager)
- Libraries:
  - `STM32duino Low Power` (`STM32LowPower`)
  - `SD`
  - `SPI` (included with the STM32 core)

---

## Arduino IDE Setup

1. Install **STM32 MCU based boards** from the Arduino Boards Manager.
2. Install the libraries listed above from the Library Manager.
3. Open **Tools** and select:

| Setting | Value |
| ------- | ----- |
| Board | Generic STM32L0 Series |
| Board part number | Generic L072CZTx |
| U(S)ART support | Enabled (generic 'Serial') |

---

## Getting Started

1. Set the power source jumper to **USB** and connect the USB-C cable.
2. Insert the SIM card and microSD card, and connect the antenna.
3. Connect the RS485 A and B lines to the RS485 device or adapter.
4. Open the sketch in the Arduino IDE and apply the board settings above.
5. Export the compiled binary from **Sketch → Export Compiled Binary**.
6. Connect the ST-Link programmer to the board's `GND`, `SWCLK`, `SWDIO` and `RESET` pins.
7. In STM32 ST-LINK Utility, go to **Target → Connect**, open the exported `.bin` file, then use **Target → Program & Verify**.
8. Open the Serial Monitor at **9600 baud** with the line ending set to **Newline**.
9. Watch the startup test results, followed by the repeating battery readings.

---

## How the Code Works

### `setup()`

1. Starts the debug serial port (`Serial`), the RS485 serial port (`Serial1`) and the modem serial port (`Serial2`), all at 9600 baud.
2. Sets the RS485 `FC` pin (`PB4`) HIGH (transmit mode).
3. Sets `BOOST_EN` (`PA4`) HIGH to enable the booster, SD card power, RS485 and 3.3 V AUX supply.
4. Starts SPI and the low power library.
5. Pulses the modem power key (`GSM_POWER` HIGH for 200 ms, then LOW) and waits 2 seconds for the modem to start.
6. Runs `SD_CHECK()`.
7. Sends `AT` and `AT+CPIN?` to the modem and prints the replies.

### `loop()`

Each cycle the sketch:

1. Sets the RS485 `FC` pin HIGH (transmit mode) and sends `RS485 01 SUCCESS`.
2. Sets the RS485 `FC` pin LOW (receive mode) and prints any received RS485 data to the Serial Monitor.
3. Blinks the LED on `PB2`.
4. Reads the battery voltage on `PB1` and prints the raw ADC value and the calculated voltage.
5. Checks for a command typed in the Serial Monitor (see [Serial Commands](#serial-commands)).
6. Forwards any modem response to the Serial Monitor.

### Battery voltage calculation

```
adcV = (raw * ADC_VREF) / ADC_MAX
batV = adcV * DIVIDER
```

### Test functions

| Function | Purpose |
| -------- | ------- |
| `SD_CHECK()` | Initializes the SD card, prints the card type and checks for a FAT16/FAT32 partition |
| `GSM_TEST()` | Sends `AT`, `AT+CPIN?`, `AT+GMR`, `AT+GSN` and `AT+CSQ` and prints the modem replies (not called by default, call it from `setup()` to run the full sequence) |
| `LOW_POWER_MODE()` | Powers down the peripherals and shuts the MCU down for 16 seconds |

### GSM test commands

| Command | Description |
| ------- | ----------- |
| `AT` | Basic communication check (the modem replies `OK`) |
| `AT+CPIN?` | SIM card status |
| `AT+GMR` | Modem firmware version (`GSM_TEST()` only) |
| `AT+GSN` | Modem IMEI (`GSM_TEST()` only) |
| `AT+CSQ` | Signal quality (`GSM_TEST()` only) |

---

## Serial Commands

Type a command in the Serial Monitor and press Enter.

> [!IMPORTANT]
> **Low power mode:** ...

| Command | Action |
| ------- | ------ |
| `LP` (not case sensitive) | Enters low power mode |
| Anything else | Sent directly to the SIM7070G modem as an AT command |

Example: sending `AT+CSQ` returns the current signal quality.

---

## Expected Serial Output

```
EC-M12-BC-C6-C-B

Initializing SD card...SD WORKING

Card type: 2
AT
OK
AT+CPIN?
+CPIN: READY
OK
Bat Raw: 332  Voltage: 3.60
-----------------------
```

The values above are examples only. The battery voltage depends on the battery condition and power source. Data received on RS485 is printed before the battery line.

---

## Low Power Mode

Send `LP` in the Serial Monitor to enter low power mode. The sketch powers the peripherals down in this order:

1. Ends SPI (`SPI.end()`).
2. Disables the booster, SD card, RS485 and 3.3 V AUX supply (`PA4` LOW).
3. Powers off the modem (`GSM_POWER` HIGH).
4. Shuts the MCU down with `LowPower.shutdown(16000)` (16 seconds).

In shutdown the current consumption drops to a few microamps. When the period ends, the MCU performs a cold start and runs `setup()` again, so all peripherals are re-initialized and the test sequence repeats.

**Notes on low power mode**

- RAM contents are lost during shutdown. Store any data that must be kept on the microSD card.
- Avoid serial communication immediately before shutdown to prevent incomplete transmissions.
- Make sure the modem is powered off before shutdown, otherwise the sleep current will be higher.
- Make sure `BOOST_EN` is LOW before shutdown so the microSD card and RS485 circuit are not left powered.
- To change the sleep time, edit the value passed to `LowPower.shutdown()` (in milliseconds).
- The `"LOW POWER MODE OFF"` message in the code is not printed, because the MCU restarts after shutdown instead of continuing.

---

## Troubleshooting

| Problem | Possible Cause | Solution |
| ------- | -------------- | -------- |
| `CARD NOT FOUND` | No SD card or poor contact | Reinsert the microSD card and confirm `PA4` is HIGH |
| `Could not find FAT16/FAT32 partition` | Card not formatted | Format the card as FAT16/FAT32 |
| No reply to `AT` | Modem not powered or wrong baud rate | Check the power key pulse on `PA1`, the antenna and the serial baud rate (9600) |
| `AT+CPIN?` does not return `READY` | SIM missing or not detected | Check the SIM card installation |
| No RS485 data received | Wrong wiring or wrong FC pin | Check the A/B lines, the common ground, and that the FC pin matches the board version (`PB4` for Version 02, `PB5` for Version 01) |
| No Serial Monitor output | Wrong board settings | Set U(S)ART support to **Enabled (generic 'Serial')**, select the correct COM port and set 9600 baud |
| Battery voltage reads incorrectly | Wrong power source or scaling | Check the power source jumper and the `ADC_VREF`, `ADC_MAX` and `DIVIDER` values |

---

## Notes

- RS485 is half-duplex. The FC pin must be HIGH to transmit and LOW to receive.
- Booster enable, SD card enable, RS485 enable and 3.3 V AUX output enable are all controlled by the single GPIO `PA4`.
- The modem is powered on with a pulse on `PA1` (HIGH for 200 ms, then LOW).
- Battery voltage is measured on `PB1` through a voltage divider that scales the battery voltage to the ADC range.
- The device uses non-rechargeable lithium batteries. Do not attempt to charge them.

---

## Resources

- User Guide: https://norvi.io/docs/ec-m12-bc-c6-c-b-user-guide-v2/
- Datasheet: https://norvi.io/docs/norvi-ec-m12-bc-c6-c-b-datasheet/
- Product documentation: https://norvi.io/docs/
- NORVI GitHub: https://github.com/NORVIControllers
- Technical support: support@norvi.io

---

| Item | Details |
| ---- | ------- |
| Product | NORVI EC-M12-BC-C6-C-B |
| MCU | STM32L072CZT6 |
| Date |14/12/2026 |
| Verified By |Kaveesha|
