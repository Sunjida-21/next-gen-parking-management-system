# Next-Gen Parking Management System

An Arduino-based academic prototype for automated vehicle access and parking slot monitoring, developed for CSE224 (Digital Logic Design Lab) at Daffodil International University in December 2024.

![Completed parking prototype](images/prototype-front.jpeg)

## Overview

The system combines RFID card identification, infrared sensors, servo-controlled barriers, an LCD and a buzzer to demonstrate automated parking management. Four parking slots are monitored individually and their occupancy is displayed on the LCD.

## Features

- RFID UID-based entry and exit authorization demonstration
- Four parking slots with IR-based occupancy detection
- Automated servo-controlled barriers
- Entry handling disabled when all four slots are occupied
- 20 × 4 LCD parking status display
- Buzzer alert for unrecognized cards

## Hardware and software

| Component | Quantity / specification |
|---|---|
| Arduino Mega 2560 | 1 |
| RC522 RFID reader | 2 |
| IR sensor | 8 (four parking, four barrier/control) |
| Servo motor | 4 (SG90 type in report) |
| I2C LCD | 20 × 4, address 0x27 |
| Buzzer | 1 |
| Breadboard, jumper wires, suitable regulated power | As required |

Software: Arduino IDE, Arduino C/C++, Servo, SPI, MFRC522, Wire and LiquidCrystal_I2C libraries.

## System workflow

```mermaid
flowchart TD
    A[Read four parking sensors] --> B[Update LCD]
    B --> C{Free parking slot?}
    C -->|Yes| D[Check entry sensor and RFID]
    D --> E[Control entry barriers or sound buzzer]
    C -->|No| F[Skip entry handling]
    E --> G[Check exit sensor and RFID]
    F --> G
    G --> H[Control exit barriers or sound buzzer]
    H --> A
```

## Project gallery

### Top view

![Top view](images/prototype-top.jpeg)

### Hardware assembly

![Hardware assembly](images/hardware-assembly.jpeg)

### Sample circuit diagram from the academic report

![Sample circuit](images/circuit-diagram.png)

The diagram is a report illustration; use the sketch pin assignments and verify actual wiring before powering hardware.

## Getting started

1. Download or clone this repository.
2. Open `Main_code_fill_Parking/Main_code_fill_Parking.ino` in Arduino IDE.
3. Install MFRC522, LiquidCrystal_I2C and Servo through Library Manager if missing. SPI and Wire are provided with the Arduino board core.
4. Select Arduino Mega or Mega 2560 and the correct serial port.
5. Review [hardware notes](docs/HARDWARE.md). Use only appropriately rated power and logic levels.
6. Replace the illustrative RFID UIDs locally with your own lab test cards. Do not commit actual access-card identifiers.
7. Verify/compile the sketch before uploading to the lab board.

## Team and academic credit

Daffodil International University — Department of Computer Science and Engineering.

| Team member | Contribution (as reported) |
|---|---|
| Arman Ahmed Miraj | System design, implementation, testing, resource allocation |
| Suraia Islam | System design, resource allocation |
| Sunjida Mahamud Sinty | System implementation, testing |
| Jahan Ibne Delowar | System design, implementation |
| Anamika Sikder | System design, testing |

Supervisor: Amir Sohel, Lecturer (Senior Scale).

## Limitations and future improvements

This is an educational prototype, not a production access-control or vehicle safety system. The original sketch uses blocking RFID loops, UID-only checks and fixed delays. These can interrupt updates and do not provide robust authentication or barrier safety. Ambient light may affect IR detection. Future improvements could include non-blocking control, sensor calibration, safer barrier control, stronger authentication, and mobile or online parking monitoring.

The academic report describes prototype testing; the repository package has not been independently compiled or tested on hardware. Original RFID identifiers were replaced with examples for public sharing. The full report is excluded because it contains student IDs and other academic information. No open-source license has been assigned pending team agreement.
