<p align="center">
  <img src="docs/images/logo.png" alt="Smart Aquaponics Logo" width="180"/>
</p>

<h1 align="center">Smart Aquaponics</h1>

<p align="center">
  <em>Automated control system for aquaponic farming</em><br><br>
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=flat-square&logo=espressif"/>
  <img src="https://img.shields.io/badge/Platform-Arduino UNO-teal?style=flat-square&logo=arduino"/>
  <img src="https://img.shields.io/badge/License-MIT-green?style=flat-square"/>
  <img src="https://img.shields.io/badge/Institution-INELEC%20Boumerdes-orange?style=flat-square"/>
  <img src="https://img.shields.io/badge/Year-2018--2019-lightgrey?style=flat-square"/>
</p>

---

## About the Project

**Smart Aquaponics** is an embedded control system that automates the management of an aquaponic farm — an integrated environment where fish farming (*aquaculture*) and soilless plant growing (*hydroponics*) work together in a closed-loop ecosystem.

The system continuously monitors environmental conditions and activates the appropriate actuators **without human intervention**, reducing manual workload, optimizing energy use through solar power, and improving the overall yield of the farm.

This project was developed as a **final year thesis** at the *National Institute of Electronics and Electrical Engineering* (INELEC), Boumerdes, Algeria, in collaboration with the *National Research and Development Center for Fisheries and Aquaculture* (CNRDPA), as part of the **CNRDPA 2018 Smart Challenge**.

> **Authors:** CHEGGOUR Selina & CHEBAHI Manel  
> **Supervisor:** Mr. Medjoudj  
> **Institution:** INELEC — Boumerdes, Algeria  
> **Period:** 2018–2019

---

## System Overview

<p align="center">
  <img src="docs/images/system-diagram.jpg" alt="Aquaponics System Diagram" width="600"/>
</p>

The system reads four inputs and drives four outputs in a continuous control loop:

| Sensor | Condition | Actuator | Action |
|--------|-----------|----------|--------|
| DHT11 (Temp) | Temperature < 29 °C | Heating element | ON |
| DHT11 (Temp) | Temperature > 32 °C | Ventilation fan | ON |
| LDR | Light level low (dark) | Grow light | ON |
| Water sensor | Water level low | Water pump | ON |

---

## Hardware

### Bill of Materials

| Component | Description |
|-----------|-------------|
| NodeMCU-32S (ESP32) | Main microcontroller — Wi-Fi & Bluetooth, 39 I/O pins |
| DHT11 | Digital temperature & humidity sensor |
| LDR (Phototransistor) | Ambient light sensor |
| Grove water sensor | Water level detection |
| 2-channel relay module | Controls heater and grow light |
| H-Bridge HW-95 (L293D) | Motor driver for water pump |
| Water pump (DC brushless) | Pumps water from fish tank to grow bed |
| 12 V fan cooler | Ventilation |
| PTC heater | Heating element |
| Solar panel 17.68 V / 150 W | Primary power supply |
| Solar panel 5 V / 2.5 W | Low-power supply |
| Rechargeable AAA lithium batteries | Backup power |
| AC-DC adapter | Auxiliary power |
| Power supply module 3.3 V / 5 V | Voltage regulation |
| 5 V USB boost regulator | Step-up for low-voltage sources |

### Pin Configuration — ESP32 (NodeMCU-32S)

| Component | GPIO | Direction |
|-----------|------|-----------|
| DHT11 data | 32 | Input |
| LDR | 33 | Input (analog) |
| Water sensor | 34 | Input (analog) |
| Heating element | 18 | Output |
| Ventilation fan | 19 | Output |
| Grow light relay | 21 | Output |
| Water pump IN1 | 16 | Output |
| Water pump IN2 | 17 | Output |

### Pin Configuration — Arduino UNO

| Component | Pin | Direction |
|-----------|-----|-----------|
| DHT11 data | D7 | Input |
| Water sensor | A0 | Input (analog) |
| LDR | A1 | Input (analog) |
| Water pump IN1 | D5 | Output |
| Water pump IN2 | D6 | Output |
| Heating element | D4 | Output |
| Ventilation fan | D2 | Output |
| Grow light relay | D13 | Output |

---

## Project Structure

```
smart-aquaponics/
├── src/
│   ├── esp32/Projetf/Projetf.ino          ← Final production controller (ESP32)
│   └── arduino-uno/projetfinal/projetfinal.ino  ← Arduino UNO implementation
├── calibration/
│   ├── DHT11/                             ← Temperature & humidity sensor
│   ├── water_level_sensor/                ← Water level sensor
│   ├── sketch_oct02a/                     ← LDR light sensor
│   ├── test_du_relay/                     ← Relay module
│   ├── test_du_circuit_int_gr_l293ne/     ← H-Bridge motor driver
│   ├── test_de_la_tension/                ← Solar panel & battery voltage
│   └── sketch_oct28a/                     ← Bluetooth / serial communication
└── docs/
    ├── thesis-en.docx                     ← English final year thesis
    ├── thesis-fr.pdf                      ← French thesis
    ├── pitch-speech.txt                   ← Project pitch (FR / EN)
    ├── images/                            ← Logo, cover, system diagram
    ├── presentation/                      ← Slides (.pptx + exported JPGs)
    └── references/                        ← ESP32 & L293D datasheets, pinouts
```

---

## Getting Started

### Dependencies

**ESP32 (primary — `src/esp32/`):**
- [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor)
- [Adafruit DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)

**Arduino UNO (`src/arduino-uno/`):**
- [DHTlib](https://github.com/RobTillaart/Arduino/tree/master/libraries/DHTlib) (`dht.h`)

### Arduino IDE

1. Install the libraries above via **Sketch → Include Library → Manage Libraries**
2. Open `src/esp32/Projetf/Projetf.ino` in Arduino IDE
3. Select board: **NodeMCU-32S** (or ESP32 Dev Module)
4. Select the correct port and click **Upload**

### arduino-cli

```bash
# ESP32
arduino-cli compile --fqbn esp32:esp32:nodemcu-32s src/esp32/Projetf/Projetf.ino
arduino-cli upload  -p <PORT> --fqbn esp32:esp32:nodemcu-32s src/esp32/Projetf/Projetf.ino

# Arduino UNO
arduino-cli compile --fqbn arduino:avr:uno src/arduino-uno/projetfinal/projetfinal.ino
arduino-cli upload  -p <PORT> --fqbn arduino:avr:uno src/arduino-uno/projetfinal/projetfinal.ino
```

---

## Calibration Sketches

Each sketch in `calibration/` tests a single component in isolation. Open the sketch, upload it, and monitor output at **9600 baud** to verify wiring before running the full system.

| Sketch | Component tested | Key output |
|--------|-----------------|------------|
| `DHT11/` | DHT11 sensor | Temperature (°C) & humidity (%) |
| `water_level_sensor/` | Grove water sensor | Raw ADC value (0–1023) |
| `sketch_oct02a/` | LDR light sensor | Raw ADC value (0–1023) |
| `test_du_relay/` | Relay module | Toggles every 10 s |
| `test_du_circuit_int_gr_l293ne/` | L293D H-Bridge | Motor runs forward |
| `test_de_la_tension/` | Solar panel / battery | Voltage mapped 0–5 V |
| `sketch_oct28a/` | Bluetooth / serial link | LED toggled by serial char |

---

## Documentation

| Document | Description |
|----------|-------------|
| [`docs/thesis-en.docx`](docs/thesis-en.docx) | Full English final year thesis |
| [`docs/thesis-fr.pdf`](docs/thesis-fr.pdf) | Full French thesis (mémoire) |
| [`docs/presentation/`](docs/presentation/) | Project slides presented at CNRDPA 2018 |
| [`docs/references/`](docs/references/) | ESP32 datasheet, NodeMCU catalogue, pinout diagrams |

---

## License

This project is licensed under the [MIT License](LICENSE).

---

<p align="center">
  <img src="docs/images/cover.jpg" alt="CNRDPA 2018 Smart Challenge" width="700"/>
</p>
