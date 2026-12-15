<div align="center">
  <img src="AttendEase_banner.png" width="100%" alt="AttendEase Project Banner">
</div>

<div align="center">

# AttendEase
### Smart RFID-Based Classroom Attendance System

An IoT-based attendance prototype using NodeMCU ESP8266, RFID technology and real-time feedback.

![Platform](https://img.shields.io/badge/Platform-NodeMCU%20ESP8266-blue?style=for-the-badge&logo=espressif)
![Language](https://img.shields.io/badge/Language-C%2B%2B-orange?style=for-the-badge&logo=cplusplus)
![Technology](https://img.shields.io/badge/Technology-RFID-green?style=for-the-badge)
![Display](https://img.shields.io/badge/Display-OLED-purple?style=for-the-badge)

</div>

---

## About the Project

**AttendEase** is a smart classroom attendance prototype developed using the NodeMCU ESP8266 microcontroller and RFID technology.

The system allows students to register their attendance by scanning their RFID cards using an MFRC522 reader.

An OLED display provides visual feedback, while LEDs and a buzzer indicate successful and invalid scans.

The system also implements a 55-minute restriction to prevent repeated registration using the same RFID card.

## Problem Statement

Traditional classroom attendance methods require manual roll calls, consume valuable lecture time and can lead to recording errors.

AttendEase explores an automated, contactless RFID-based approach to simplify the attendance registration process.

## Key Features

- **RFID Identification:** Reads unique card IDs using the MFRC522 module.
- **Duplicate Scan Prevention:** Prevents the same card from registering again within 55 minutes.
- **OLED Interface:** Displays welcome messages, registration status and invalid scan notifications.
- **LED Indicators:** Green LED indicates successful registration; red LED indicates invalid scans.
- **Audio Feedback:** Buzzer provides different beep patterns for successful and invalid scans.
- **Serial Monitoring:** Displays scanned RFID UIDs and registration information through the Serial Monitor.

## How It Works

1. The NodeMCU initializes the RFID reader and OLED display.
2. The OLED displays a welcome message.
3. The student taps their RFID card on the MFRC522 reader.
4. The system reads the card's unique identification number (UID).
5. The firmware checks whether the card has already been registered within the previous 55 minutes.
6. If valid, the system displays a success message and activates the green LED with one beep.
7. If invalid, the system displays an error message and activates the red LED with two beeps.
8. The system returns to the card-scanning screen.

## Hardware Components

| Component | Purpose |
|---|---|
| NodeMCU ESP8266 | Main microcontroller |
| RFID-RC522 | Reads RFID cards |
| RFID Cards / Tags | Student identification |
| 0.96-inch OLED Display | Displays system messages |
| Green LED | Successful registration indicator |
| Red LED | Invalid scan indicator |
| Buzzer | Audio feedback |
| Breadboard | Circuit assembly |
| Jumper Wires | Hardware connections |

## Pin Configuration

| Module | Module Pin | NodeMCU Pin |
|---|---|---|
| RC522 | SDA / SS | D8 |
| RC522 | SCK | D5 |
| RC522 | MOSI | D7 |
| RC522 | MISO | D6 |
| RC522 | RST | D0 |
| OLED | SDA | D2 |
| OLED | SCL | D1 |
| Green LED | Positive | D3 |
| Red LED | Positive | RX / GPIO3 |
| Buzzer | Positive | D4 |

**Note:** Follow the circuit's specified voltage requirements when connecting the modules.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- MFRC522 Library
- Adafruit GFX Library
- Adafruit SSD1306 Library

## Installation & Setup

1. Install the Arduino IDE.
2. Configure the ESP8266 board package.
3. Install the required libraries.
4. Connect the hardware according to the pin configuration.
5. Open `AttendEase.ino` in Arduino IDE.
6. Select the appropriate NodeMCU ESP8266 board and COM port.
7. Upload the firmware.
8. Open Serial Monitor at 115200 baud.
9. Scan an RFID card to test the system.

## Project Files

| File | Description |
|---|---|
| `AttendEase.ino` | Arduino firmware |
| `Project_Report.docx` | Detailed project report |
| `Project Report.pptx` | Project presentation |

## Circuit Diagram

<div align="center">
  <img src="Circuit_Diagram.png" width="90%" alt="AttendEase Circuit Diagram">
</div>

---

## Implementation Notes

The submitted academic project report documents the OLED-only configuration of AttendEase.

The latest firmware in this repository additionally incorporates green and red LED indicators and buzzer feedback.

The current firmware implements RFID identification and a 55-minute duplicate-scan restriction. Features such as NTP synchronization, a 15-minute attendance window and cloud dashboard integration are documented as part of the proposed project design but are not implemented in this firmware version.

## Future Scope

- Cloud-based attendance management.
- Teacher and HOD dashboards.
- Automated attendance reports.
- Offline attendance data storage.
- Custom PCB and enclosure.

## Project Team

Developed as a Computer Engineering Workshop project at:

**MIT School of Computing**  
**MIT ADT University, Pune**

**Student Name:**
- Nishit Nayan

**Project Guide:** Prof. Vishnu Suryawanshi

**Group Code:** SOC10-08

---

<div align="center">

### AttendEase
*Making Classroom Attendance Smarter.*

</div>
