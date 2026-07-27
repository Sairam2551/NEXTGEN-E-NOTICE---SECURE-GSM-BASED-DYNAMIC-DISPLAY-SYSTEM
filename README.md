# NEXTGEN-E-NOTICE--SECURE-GSM-BASED-DYNAMIC-DISPLAY-SYSTEM

## 📌 Overview

NEXTGEN E-NOTICE is an embedded systems project that enables secure wireless updating of a scrolling LED notice board using SMS. The system authenticates the sender and validates the SMS format before updating the display, preventing unauthorized users from modifying the notice board.

The project is developed using the LPC2148 ARM7 microcontroller, GSM module, EEPROM, and four 8×8 LED dot matrix displays.

---

## ✨ Features

- Secure SMS-based notice board updates
- Authorized mobile number verification
- Security code validation
- SMS syntax verification
- EEPROM storage for power failure recovery
- Scrolling LED display
- Unauthorized access detection
- Alert SMS for unauthorized users
- Update authorized mobile number via SMS
- Retrieve current display message via SMS

---
## Block Diagram

<img width="1448" height="1086" alt="image" src="https://github.com/user-attachments/assets/7c228ea3-7a29-4bc6-8e19-5e8943e2fb86" />

---
## 🛠 Hardware Requirements

- LPC2148 ARM7 Microcontroller
- GSM Module (M660A)
- Four 8×8 Dot Matrix Displays
- 74HC164 Shift Registers
- 74HC573 Latch IC
- AT24C256 EEPROM
- MAX232 (Optional)
- USB to UART Converter

---

## 💻 Software Requirements

- Embedded C
- Keil uVision
- Flash Magic

---

## 📂 Project Structure

```
Project/
│
├── projectmain.c
├── uart.c
├── uart.h
├── gsm.c
├── gsm.h
├── eeprom.c
├── eeprom.h
├── dotmatrix.c
├── dotmatrix.h
├── font.c
├── font.h
├── delay.c
├── delay.h
├── Makefile (optional)
└── README.md
```

---

## ⚙ Working Principle

1. System initializes UART, GPIO, EEPROM, GSM module, and LED display.
2. Reads the previously stored message from EEPROM.
3. Continuously scrolls the stored message.
4. Waits for incoming SMS.
5. Verifies sender's mobile number.
6. Validates security code and SMS format.
7. If valid:
   - Updates EEPROM
   - Deletes processed SMS
   - Displays the new scrolling message
8. If invalid:
   - Sends error or alert SMS
   - Deletes the SMS
   - Continues displaying the previous message

---

<img width="1599" height="973" alt="image" src="https://github.com/user-attachments/assets/75681df6-9522-47e2-ad30-56dc760399ee" />

## 📱 Supported SMS Commands

### Update Display

```
0786DPROJECT STARTED$
```

Example:

```
0786DWELCOME TO ECE$
```

---

### Update Authorized Mobile Number

```
0786M9866666699$
```

---

### Retrieve Current Display Message

```
0786I$
```

---

## 🔐 Security Mechanism

- Accepts commands only from the authorized mobile number.
- Verifies security code before processing.
- Checks complete SMS syntax.
- Sends alert SMS for unauthorized access.
- Rejects invalid commands.
- Deletes invalid SMS automatically.
- Stores messages safely in EEPROM.

---

## 🚀 Applications

- Colleges
- Universities
- Schools
- Government Offices
- Industries
- Corporate Offices
- Railway Stations
- Bus Stations
- Hospitals
- Public Information Systems

---

## 📖 Future Improvements

- Android Application
- Wi-Fi Support
- Bluetooth Connectivity
- Cloud Integration
- Web Dashboard
- Multi-user Authentication
- OLED/TFT Display Support

---

## 👨‍💻 Developed By

**Dasari Sairam**

Electronics and Communication Engineering

---

## 📄 License

This project is developed for educational and learning purposes.

Feel free to use and modify it with proper credit.

---

## ⭐ If you like this project

Give this repository a ⭐ on GitHub.
