# NORVI EC-M12-BC-C6-C-A – Hardware Test Code

This example is a hardware test sketch for the **NORVI EC-M12-BC-C6-C-A**, an IP67-rated, battery-powered cellular IoT data logger built on the ultra-low-power **STM32L072CZT6** MCU. It checks the main on-board peripherals in one run: the I2C bus and ADS1115 ADC, the two 4–20 mA current inputs, battery voltage monitoring, the microSD card, the SIM7070G cellular modem, the user LED, and the low-power shutdown mode.

> This sketch is intended only for initial testing and evaluation. It does not represent the final firmware.

## Features Tested

| Feature | Description |
| ------- | ----------- |
| Booster / sensor supply | Booster, SD card and 3.3 V AUX power enabled on PA4 |
| ADS1115 initialization | 16-bit ADC at address `0x49` for the analog inputs |
| I2C bus scan | Scans the I2C bus (Wire2) and lists detected devices |
| 4–20 mA inputs | Two current input channels (ADS1115 channels 0 and 1) |
| Battery monitoring | Battery voltage measured through a voltage divider (ADS1115 channel 2) |
| microSD card | SPI card initialization, card type and FAT16/FAT32 partition check |
| Cellular modem | SIM7070G power-up and AT command test (SIM status, firmware, IMEI, signal quality) |
| User LED | LED on `PB11` blinks in every loop cycle |
| Booster / sensor supply | Booster, SD card and 3.3 V AUX power enable on `PA4` |
| Low power mode | Peripherals powered down, then MCU shutdown for 16 seconds, triggered by the `LP` command |
| GSM serial passthrough | Any other command typed in the Serial Monitor is forwarded to the modem |

## Hardware Requirements

- NORVI EC-M12-BC-C6-C-A
- USB-C cable (programming and serial debugging)
- ST-Link programmer (for uploading the exported binary through the SWD pins)
- 4–20 mA sensor or current source (for the current input test)
- Active SIM card (for the cellular test)
- microSD card, formatted FAT16/FAT32 (for the SD card test)
- Antenna connected to the modem

### Before powering the device

- Check the battery polarity before inserting the batteries.
- Set the on-board **power source jumper** to the **USB** side while programming and testing, to save the battery.
- Set the **sensor supply selector switch (S2)** to **5 V** or **12 V** to match the connected sensor.
- Confirm the SIM card and microSD card are properly installed.
- Keep the input current within the 4–20 mA range.

---

## Pin Configuration

| Function | Pin |
| -------- | --- |
| I2C SCL | `PA9` |
| I2C SDA | `PA10` |
| GSM power key | `PA1` |
| GSM TX (MCU) | `PA2` |
| GSM RX (MCU) | `PA3` |
| SD card MISO | `PA6` |
| SD card MOSI | `PA7` |
| SD card SCLK | `PA5` |
| SD card chip select | `PB0` |
| User LED | `PB11` |
| Booster / SD card / 3.3 V AUX enable | `PA4` |

### Device Settings

| Item | Value |
| ---- | ----- |
| ADS1115 I2C address | `0x49` |
| ADS1115 gain | `GAIN_ONE` (±4.096 V, 1 bit = 0.125 mV) |
| Debug serial baud rate | 115200 |
| Modem serial baud rate | 115200 |
| Battery voltage divider factor | `V_Factor = 3.3 / 1.65` (= 2) |
| Current scaling factor | `mA_Factor = 4.096 / 3269.826` |

---

## Software Requirements

- Arduino IDE
- **STM32 MCU based boards** package (install from the Boards Manager)
- Libraries:
  - `Adafruit ADS1X15`
  - `STM32duino Low Power` (`STM32LowPower`)
  - `SD`
  - `SPI` and `Wire` (included with the STM32 core)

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
3. Open the sketch in the Arduino IDE and apply the board settings above.
4. Export the compiled binary from **Sketch → Export Compiled Binary**.
5. Connect the ST-Link programmer to the board's `GND`, `SWCLK`, `SWDIO` and `RESET` pins.
6. In STM32 ST-LINK Utility, go to **Target → Connect**, open the exported `.bin` file, then use **Target → Program & Verify**.
7. Open the Serial Monitor at **115200 baud** with the line ending set to **Newline**.
8. Watch the startup test results, followed by the repeating sensor readings.

---

## How the Code Works

### `setup()`

1. Starts the debug serial port (`Serial`, 115200) and the modem serial port (`Serial2`, 115200).
2. Sets `BOOST_EN` (`PA4`) HIGH to enable the booster, SD card power and 3.3 V AUX supply.
3. Starts SPI and the low power library.
4. Pulses the modem power key (`GSM_POWER` HIGH for 200 ms, then LOW) and waits 2 seconds for the modem to start.
5. Starts the I2C bus (`Wire2`) and initializes the ADS1115 at `0x49`. If initialization fails, the sketch stops with an error message.
6. Runs `I2C_SCAN()`, `SD_CHECK()` and `GSM_TEST()`.

### `loop()`

Each cycle the sketch:

1. Blinks the LED on `PB11`.
2. Reads the two current inputs and converts them to mA:
   - `current0` from ADS1115 channel 0
   - `current1` from ADS1115 channel 1
3. Reads the battery voltage from ADS1115 channel 2 and scales it with the divider factor.
4. Prints all readings to the Serial Monitor.
5. Checks for a command typed in the Serial Monitor (see [Serial Commands](#serial-commands)).
6. Forwards any modem response to the Serial Monitor.

### Test functions

| Function | Purpose |
| -------- | ------- |
| `I2C_SCAN()` | Scans addresses 1–126 and prints every device found (the ADS1115 should appear at `0x49`) |
| `SD_CHECK()` | Initializes the SD card, prints the card type and checks for a FAT16/FAT32 partition |
| `GSM_TEST()` | Sends `AT`, `AT+CPIN?`, `AT+GMR`, `AT+GSN` and `AT+CSQ` and prints the modem replies |
| `LOW_POWER_MODE()` | Powers down the peripherals and shuts the MCU down for 16 seconds |

### GSM test commands

| Command | Description |
| ------- | ----------- |
| `AT` | Basic communication check (the modem replies `OK`) |
| `AT+CPIN?` | SIM card status |
| `AT+GMR` | Modem firmware version |
| `AT+GSN` | Modem IMEI |
| `AT+CSQ` | Signal quality |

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
EC-M12-BC-C6-C-D
Scanning...
I2C device found at address 0x49  !
Scanning complete

Initializing SD card...SD WORKING

Card type: 2
GSM TEST
AT
OK
...
GSM TEST DONE
Current 0: 0.00 mA
Current 1: 0.00 mA
BATTERY VOLTAGE : 3.60 V
-----------------------
```

The values above are examples only. Current readings depend on the connected sensor, and the battery voltage depends on the battery condition and power source.

---

## Low Power Mode

Send `LP` in the Serial Monitor to enter low power mode. The sketch powers the peripherals down in this order:

1. Ends SPI (`SPI.end()`).
2. Ends I2C (`Wire2.end()`).
3. Turns the LED off (`PB11` LOW).
4. Disables the booster, SD card and 3.3 V AUX supply (`PA4` LOW).
5. Powers off the modem (`GSM_POWER` HIGH).
6. Shuts the MCU down with `LowPower.shutdown(16000)` (16 seconds).

In shutdown the current consumption drops to a few microamps. When the period ends, the MCU performs a cold start and runs `setup()` again, so all peripherals are re-initialized and the test sequence repeats.

**Notes on low power mode**

- RAM contents are lost during shutdown. Store any data that must be kept on the microSD card.
- Avoid serial communication immediately before shutdown to prevent incomplete transmissions.
- Make sure the modem is powered off before shutdown, otherwise the sleep current will be higher.
- To change the sleep time, edit the value passed to `LowPower.shutdown()` (in milliseconds).
- The `"LOW POWER MODE OFF"` message in the code is not printed, because the MCU restarts after shutdown instead of continuing.

---

## Troubleshooting

| Problem | Possible Cause | Solution |
| ------- | -------------- | -------- |
| `Failed to initialize ADS 1 .` | ADS1115 not responding | Check the supply (`BOOST_EN`/`PA4`), the I2C lines (`PA9`/`PA10`) and the address `0x49` |
| `No I2C devices found` | I2C bus or power issue | Check the power source jumper and the sensor supply |
| `CARD NOT FOUND` | No SD card or poor contact | Reinsert the microSD card and confirm `PA4` is HIGH |
| `Could not find FAT16/FAT32 partition` | Card not formatted | Format the card as FAT16/FAT32 |
| No reply to `AT` | Modem not powered or wrong baud rate | Check the power key pulse on `PA1`, the antenna and the serial baud rate |
| `AT+CPIN?` does not return `READY` | SIM missing or not detected | Check the SIM card installation |
| No Serial Monitor output | Wrong board settings | Set U(S)ART support to **Enabled (generic 'Serial')** and select the correct COM port |
| Current reads 0 mA | Sensor not connected or not powered | Check the wiring, the 5 V / 12 V selector switch and the M8 cable |

---

## Notes

- The ADS1115 is read at I2C address `0x49` and connected on `PA9` (SCL) and `PA10` (SDA).
- Booster enable, SD card enable and 3.3 V AUX output enable are all controlled by the single GPIO `PA4`.
- The modem is powered on with a pulse on `PA1` (HIGH for 200 ms, then LOW).
- Battery voltage is measured through a voltage divider that scales the battery voltage to the ADC range.
- The device uses non-rechargeable lithium batteries. Do not attempt to charge them.

---

## Resources

- User Guide: https://norvi.io/docs/ec-m12-bc-c6-c-a-user-guide-v2/
- Datasheet: https://norvi.io/docs/ec-m12-bc-c6-c-a-datasheet/
- Product documentation: https://norvi.io/docs/
- NORVI GitHub: https://github.com/NORVIControllers
- Technical support: support@norvi.io

---

| Item | Details |
| ---- | ------- |
| Product | NORVI EC-M12-BC-C6-C-A |
| MCU | STM32L072CZT6 |
| Date |14/12/2026 |
| Verified By |Kaveesha|
