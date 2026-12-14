# NORVI EC-M12-BC-C6-C Series (V2)

### Battery-Powered Cellular IoT Data Logger

| | |
|---|---|
| **Manufacturer** | ICONIC DEVICES PVT LTD (NORVI) |
| **Product family** | EC-M12 |
| **Part numbers** | EC-M12-BC-C6-C-A, -B, -C, -D |
| **Product type** | NORVI Sensor Node |
| **Document** | Product overview and deployment summary |
| **Release** | V2 |
| **Date** | December 2026 |

---

## Table of Contents

1. [Overview](#1-overview)
2. [Key Features](#2-key-features)
3. [Product Variants](#3-product-variants)
4. [Typical Applications](#4-typical-applications)
5. [System Architecture](#5-system-architecture)
6. [Technical Specifications](#6-technical-specifications)
7. [Getting Started](#7-getting-started)
8. [Programming and Integration](#8-programming-and-integration)
9. [Power and Battery Management](#9-power-and-battery-management)
10. [Installation Guidelines](#10-installation-guidelines)
11. [Troubleshooting](#11-troubleshooting)
12. [Safety and Regulatory Information](#12-safety-and-regulatory-information)
13. [Documentation Package](#13-documentation-package)
14. [Frequently Asked Questions](#14-frequently-asked-questions)
15. [Support and Contact](#15-support-and-contact)

---

## 1. Overview

The **EC-M12-BC-C6-C** series is a rugged, IP67-rated, battery-powered cellular data logger designed for unattended monitoring at remote and off-grid sites. Built around an ultra-low-power STM32L072 microcontroller and a SIMCom SIM7070 multi-mode cellular modem, the device wakes on a schedule, reads field sensors, stores data locally and transmits it to a cloud platform over LTE Cat-M1, NB-IoT or 2G.

Two non-rechargeable lithium thionyl chloride cells provide a combined capacity of 38,000 mAh, supporting multi-year autonomous operation. The series is offered in four input configurations on a single common hardware platform, so the same enclosure, modem, battery system and firmware environment can be used across analog, serial and digital sensing applications.

---

## 2. Key Features

| Area | Capability |
|---|---|
| **Autonomy** | 2 × ER34615H (3.6 V, 19,000 mAh) lithium thionyl chloride cells, 38,000 mAh total. Up to 5-7 years of operation depending on reporting interval and conditions |
| **Connectivity** | SIMCom SIM7070: LTE Cat-M1, NB-IoT (NB1/NB2), GSM/GPRS fallback |
| **Processing** | STM32L072CZT6 (Arm Cortex-M0+, up to 32 MHz, 20 KB RAM, 192 KB flash) |
| **Data integrity** | MicroSD slot (SPI) for local buffering. DS3231 real-time clock with CR2032 backup for accurate timestamps |
| **Sensor interface** | M8 8-pin connector with 12 V / 5 V sensor supply |
| **Enclosure** | IP67, ABS + polycarbonate, wall or pole mounting |
| **Environment** | -40 °C to +85 °C operating temperature |
| **Development** | Open firmware, programmable with the Arduino IDE through a Mini USB port |
| **Compliance** | EN 61131-2, EN 61010-1, EN IEC 61010-2-201, EMC Directive 2014/30/EU |

---

## 3. Product Variants

All variants share the same enclosure, battery system, modem, microcontroller and mounting options. Only the field input configuration differs.

| Part Number | Model | Field Inputs | Intended Use |
|---|---|---|---|
| **EC-M12-BC-C6-C-A** | A | 2 × 4-20 mA analog | Pressure, level and other standard process transmitters |
| **EC-M12-BC-C6-C-B** | B | 1 × RS-485 | Modbus and other serial industrial instruments |
| **EC-M12-BC-C6-C-C** | C | 2 × digital inputs | Pulse counting, flow meters, switch and contact monitoring |
| **EC-M12-BC-C6-C-D** | D | 1 × digital input, 2 × analog (4-20 mA / 0-10 V) | Mixed discrete and analog installations |

### Selection guide

| If your sensor provides... | Select |
|---|---|
| A 4-20 mA current loop signal | **A** |
| An RS-485 (Modbus) serial interface | **B** |
| Pulses or a dry contact | **C** |
| A combination of one digital signal and analog signals (4-20 mA or 0-10 V) | **D** |

---

## 4. Typical Applications

- Water tank and reservoir level monitoring
- Borehole and groundwater level monitoring
- Pressure and flow data logging
- Pulse-output flow metering and utility metering
- Environmental and agricultural monitoring
- Remote industrial asset monitoring
- Data feeds for SCADA and cloud dashboards
- Any installation without mains power or reliable local network access

---

## 5. System Architecture

```
                 +--------------------------------------------+
  Field sensor   |               EC-M12 Logger                |        Cloud
  (4-20 mA /     |                                            |      platform
  RS-485 /       |  M8 connector --> STM32L072 MCU --> SIM7070 | -->  (MQTT / HTTP)
  digital)       |       |              |   |        modem    |
                 |  12V/5V supply   DS3231 RTC  MicroSD       |
                 |                                            |
                 |   2 x ER34615H lithium battery pack        |
                 +--------------------------------------------+
```

### Operating cycle

| Step | Phase | Description |
|---|---|---|
| 1 | **Sleep** | The MCU remains in an ultra-low-power state between measurements |
| 2 | **Wake** | The real-time clock alarm wakes the system on the configured schedule |
| 3 | **Measure** | The sensor supply is enabled and the inputs are read |
| 4 | **Log** | Readings are timestamped and, if configured, stored on the microSD card |
| 5 | **Transmit** | The modem registers on the network and uploads the data |
| 6 | **Sleep** | Peripherals are powered down and the device returns to sleep |

Battery life is determined mainly by how often the device wakes and connects, by sensor warm-up time, signal quality and temperature.

---

## 6. Technical Specifications

### 6.1 Processing and storage

| Parameter | Specification |
|---|---|
| Microcontroller | STMicroelectronics STM32L072CZT6, Arm Cortex-M0+, up to 32 MHz |
| Memory | 20 KB RAM, 192 KB flash, 6 KB data EEPROM |
| Removable storage | MicroSD card slot, SPI interface, up to 128 GB |
| Real-time clock | DS3231 with CR2032 backup battery |

### 6.2 Cellular communication

| Parameter | Specification |
|---|---|
| Modem | SIMCom SIM7070 |
| Technologies | LTE Cat-M1, NB-IoT (NB1/NB2), GSM/GPRS fallback (2G) |
| Cat-M / NB-IoT bands | B1, B2, B3, B4, B5, B8, B12, B13, B18, B19, B20, B26, B27, B28, B66 |
| 2G bands | Quad-band 850 / 900 / 1800 / 1900 MHz |
| Data rate, Cat-M1 | Up to 588 kbps downlink / 1119 kbps uplink |
| Data rate, NB-IoT | Up to 26 kbps downlink / 62.5 kbps uplink |
| Data rate, GPRS | 85.6 kbps downlink / uplink |
| Antenna connector | RP-SMA |

### 6.3 Inputs and sensor power

| Parameter | Specification |
|---|---|
| Field connector | M8, 8-pin |
| Sensor supply | 12 V DC / 5 V DC |
| Model A inputs | 2 × 4-20 mA analog |
| Model B inputs | 1 × RS-485 |
| Model C inputs | 2 × digital |
| Model D inputs | 1 × digital, 2 × analog (4-20 mA / 0-10 V) |

### 6.4 Power

| Parameter | Specification |
|---|---|
| Primary supply | 2 × ER34615H, 3.6 V, 19,000 mAh, non-rechargeable Li-SOCl₂ |
| Total capacity | 38,000 mAh |
| Auxiliary supply | 5 V via Mini USB (programming and debugging) |
| Battery isolation | Isolation jumper |

### 6.5 Mechanical and environmental

| Parameter | Specification |
|---|---|
| Enclosure | ABS + polycarbonate |
| Ingress protection | IP67 |
| Dimensions | 146 × 50 × 90 mm |
| Mounting | Wall or pole |
| Operating temperature | -40 °C to +85 °C |
| Operating altitude | 0 to 2000 m |
| Indicators | Network (connectivity) LED, reset button |
| Debug and programming | Mini USB, programmer header |

### 6.6 Electrostatic discharge immunity

| Port | Contact / Air |
|---|---|
| VBAT / GND | ±5 kV / ±10 kV |
| Antenna | ±5 kV / ±10 kV |
| USB | ±4 kV / ±8 kV |
| UART | ±4 kV / ±6 kV |
| Other pads | ±1 kV / ±2 kV |

---

## 7. Getting Started

### 7.1 Requirements

| Item | Notes |
|---|---|
| IoT SIM card | NB-IoT or LTE-M data plan supported in your region |
| Compatible sensor | Matching the variant input type |
| Cloud endpoint | For example Datacake, ThingsBoard, Azure IoT Hub or an MQTT broker |
| Mini USB cable | For programming and bench testing |
| Arduino IDE | For firmware loading and customization |

### 7.2 Commissioning procedure

1. Insert the SIM card and, if required, a microSD card.
2. Attach the cellular antenna before powering the unit.
3. Connect the sensor to the M8 connector following the wiring in the variant Quick Start Guide.
4. Power the unit over USB for bench testing. Do not use the battery during development.
5. Load the example firmware through the Arduino IDE and set the network and cloud parameters.
6. Confirm network registration on the network LED and verify data arrival in the cloud platform.
7. Fit the battery, close and seal the enclosure, and install at the site.

> **Note:** Powering over USB during programming and testing preserves battery capacity.

---

## 8. Programming and Integration

| Topic | Details |
|---|---|
| Development environment | Arduino IDE |
| Programming interface | Mini USB port and programmer header |
| Example firmware | Test sketch covering most hardware features, and a sensor-to-cloud sketch (Datacake), published on the NORVI GitHub |
| Data protocols | Depends on firmware. MQTT and HTTP are supported in the available examples |
| Reference integrations | Datacake, Azure IoT Hub (X.509 certificates), MQTT with RS-485 Modbus data |

Application notes are available for sleep-mode power optimization, low-power 4-20 mA sensing, SD-card data logging with timestamps and reservoir level monitoring (see Section 13).

---

## 9. Power and Battery Management

- Power is supplied by two non-rechargeable ER34615H lithium thionyl chloride cells, 38,000 mAh in total.
- Lithium thionyl chloride chemistry offers very low self-discharge, which suits multi-year deployments.
- Use the battery isolation jumper to disconnect the battery during storage and service.
- Battery life is influenced by:
  - Reporting interval (the most significant factor)
  - Sensor warm-up time and current draw from the sensor supply
  - Cellular signal strength and registration time
  - Operating temperature
- For the longest service life, use the longest practical reporting interval and a sensor with a fast start-up time.

---

## 10. Installation Guidelines

| Guideline | Recommendation |
|---|---|
| Mounting | Wall or pole mount, antenna end up where possible |
| Antenna | Position for the best signal and keep clear of large metal surfaces |
| Cable entry | Use the M8 connector and keep all connectors fully tightened to maintain IP67 |
| Sensor wiring | Follow the variant wiring diagram. Use shielded cable for long runs, especially for RS-485 |
| Enclosure | Close and seal fully after installation. Do not leave the unit open in wet conditions |
| Site survey | Verify cellular coverage for the selected technology (NB-IoT or LTE-M) before deployment |

---

## 11. Troubleshooting

| Symptom | Check |
|---|---|
| No cloud data | Confirm SIM activation and data plan, antenna connection and local NB-IoT or LTE-M coverage |
| Device does not start | Check battery connection and isolation jumper. Try USB power to confirm the board is operating |
| Incorrect sensor values | Check wiring, sensor supply voltage and the input type of the variant |
| RS-485 (Model B) no response | Check A/B polarity, baud rate, device address and cable shielding |
| Pulse counts missing (Model C) | Check input wiring and the pulse rate against firmware settings |
| Timestamps incorrect | Check the real-time clock backup battery and time synchronization in firmware |
| Short battery life | Increase the reporting interval, check sensor current draw and review signal strength |

If the issue persists, contact support with the part number, firmware version and a description of the problem.

---

## 12. Safety and Regulatory Information

### Compliance

| Standard | Description |
|---|---|
| EN 61131-2:2007 | Programmable controllers, equipment requirements and tests |
| EN 61010-1:2010+A1:2019 | Safety requirements for electrical equipment for measurement, control and laboratory use |
| EN IEC 61010-2-201:2018 | Particular requirements for control equipment |
| 2014/30/EU | Electromagnetic Compatibility Directive (Annex III, Part B, Module C) |

### Battery safety

- The cells are **non-rechargeable**. Do not charge, short-circuit, crush, puncture, heat or incinerate them.
- Replace only with the specified ER34615H cells.
- Follow local regulations for transport, handling and disposal of lithium batteries.
- Isolate the battery before servicing the unit.

---

## 13. Documentation Package

| Document | A | B | C | D |
|---|---|---|---|---|
| Datasheet | Yes | Yes | Yes | Yes |
| Quick Start Guide | Yes | Yes | Yes | Yes |
| User Guide | Yes | Yes | Yes | Yes |
| User Guide V2 | Yes | Yes | n/a | n/a |

**Application notes and tutorials**

- Smart reservoir level monitoring system
- Low-power applications: sleep mode
- 4-20 mA sensor low-power application
- Data logger with SD card and timestamps (low-power guide)
- RS-485 Modbus data over MQTT (Model B)
- Secure data to Azure IoT Hub with X.509 certificates

All documents are available from the NORVI documentation portal.

---

## 14. Frequently Asked Questions

**How long will the battery last?**
Up to 5-7 years in typical use. Actual life depends on reporting interval, signal strength, sensor warm-up time and temperature.

**What happens when the network is unavailable?**
Readings can be buffered on the microSD card and transmitted when the connection returns.

**Which networks are supported?**
LTE Cat-M1 and NB-IoT, with 2G/GPRS fallback. Confirm support with your SIM provider for your region.

**Can I use my own cloud platform?**
Yes. The firmware is open and programmed through the Arduino IDE, so data can be sent to the platform of your choice.

**Can the device power my sensor?**
Yes. A 12 V / 5 V sensor supply is provided on the connector. Sensor current draw directly affects battery life.

**Can the battery be recharged?**
No. The cells are non-rechargeable lithium thionyl chloride.

---

## 15. Support and Contact

For technical support, variant selection or integration assistance:

| | |
|---|---|
| **Email** | support@norvi.io |
| **Phone** | +94 77 111 1776 |
| **Company** | ICONIC DEVICES PVT LTD |
| **Address** | Green Cliff 2, Midigama East, Weligama, Sri Lanka 81700 |

Please include the part number, firmware version and a short description of the issue when contacting support.

---

## Revision History

| Version | Date | Description |
|---|---|---|
| V2 | December 2026 | Professional product overview for the EC-M12-BC-C6-C series |

---

*© 2026 NORVI Controllers. All rights reserved. Specifications are subject to change without notice.*
