# 📡 Modern Morse Code Communication System

> A bidirectional wireless Morse code communication system built with two Arduino Uno boards and NRF24L01+ RF transceivers — encoding, transmitting, and decoding Morse signals in real time with full audio-visual feedback and LCD display.

![Project Status](https://img.shields.io/badge/Status-Completed-brightgreen)
![Platform](https://img.shields.io/badge/Platform-Arduino%20Uno-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B%20%2F%20Arduino-orange)
![Modulation](https://img.shields.io/badge/Modulation-FSK%20%7C%202.4GHz-purple)
![Team](https://img.shields.io/badge/Team-3%20Members-lightgrey)
![University](https://img.shields.io/badge/Bani%20Suef%20University-Communication%20Dept-red)

---

## 📸 Demo

<img width="463" height="463" alt="image" src="https://github.com/user-attachments/assets/8b773964-6b42-450f-9e07-51ddcfdf1f7e" />

---

## 📋 Table of Contents

- [Overview](#-overview)
- [The Inspiration](#-the-inspiration)
- [Features](#-features)
- [Hardware Components](#-hardware-components)
- [System Architecture](#-system-architecture)
- [Communication Theory](#-communication-theory)
- [Proteus Simulation](#-proteus-simulation)
- [Getting Started](#-getting-started)
- [How to Use](#-how-to-use)
- [Results](#-results)
- [Limitations & Future Work](#-limitations--future-work)
- [Team & Contributions](#-team--contributions)
- [References](#-references)

---

## 🔭 Overview

This project presents a **modern reimagination of Morse code communication**, built as part of the Communication Systems course at Bani Suef University. The system uses two Arduino Uno microcontrollers connected via NRF24L01+ wireless transceiver modules to send and receive Morse code messages in real time.

Each device can switch between **Transmit (TX)** and **Receive (RX)** modes, allowing true bidirectional communication. Users input Morse code manually via buttons, and the system handles encoding, wireless transmission using **Frequency Shift Keying (FSK)**, decoding, and display on a 16x2 LCD — all with synchronized LED and buzzer feedback.

The project was modeled and validated in **Proteus simulation** before hardware implementation.

---

## 💡 The Inspiration

Morse code was invented in the 1830s by **Samuel F. B. Morse**, who was motivated by a deeply personal tragedy — receiving news of his wife's death too late due to the slow communication methods of the era. This drove him to revolutionize how information travels across distances.

The first official Morse message — *"What hath God wrought?"* — was sent from Washington to Baltimore in 1844, and the technology became the backbone of railroads, military, aviation, and maritime communication for over a century.

Our motivation was to bridge that history with modern embedded systems — taking a classical protocol and re-implementing it with wireless digital technology, microcontrollers, and FSK modulation studied in our course.

---

## ✨ Features

- 📶 **Bidirectional wireless communication** — both devices can TX and RX
- 🔘 **5-button Morse input** — dot, dash, space, clear/backspace, mode switch
- 💡 **Real-time LED feedback** — separate LEDs for dot, dash, space, TX mode, RX mode
- 🔊 **Buzzer audio feedback** — short beep for dot, long beep for dash
- 🖥️ **16x2 I2C LCD display** — shows live Morse input and decoded text simultaneously
- 🔁 **Auto-decode on timeout** — character decoded automatically after 1 second of inactivity
- ❌ **Short press clear** — clears current Morse sequence
- ⌫ **Long press backspace** — deletes last decoded character from message
- 📡 **FSK modulation over 2.4 GHz ISM band** — license-free, globally usable
- 🧪 **Proteus simulation** — fully modeled before physical build

---

## 🔧 Hardware Components

| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno | 2 | Main microcontroller for each device |
| NRF24L01+ Transceiver | 2 | Wireless communication over 2.4 GHz |
| Push Buttons | 5 per device | Morse input (dot, dash, space, clear, mode) |
| LEDs | 5 per device | Visual feedback (dot, dash, space, TX, RX) |
| Buzzer | 1 per device | Audio feedback for dots and dashes |
| 16x2 I2C LCD | 1 per device | Display Morse sequence and decoded message |
| Jumper Wires | — | Circuit connections |
| USB Power Supply | 2 | Powers each Arduino board |

---

## 🏗️ System Architecture

```
DEVICE 1 (TX)                          DEVICE 2 (RX)
─────────────────────────────────────────────────────────
[Buttons x5]                           [Buttons x5]
     │                                      │
     ▼                                      ▼
[Arduino Uno 1] ◄──── FSK / 2.4GHz ────► [Arduino Uno 2]
     │          NRF24L01+    NRF24L01+      │
     ├─► [LEDs x5]                          ├─► [LEDs x5]
     ├─► [Buzzer]                           ├─► [Buzzer]
     └─► [16x2 LCD]                         └─► [16x2 LCD]
```

**Signal flow:**

```
User presses button
       │
       ▼
Morse element generated (. or -)
       │
       ▼
FSK modulated → transmitted via NRF24L01+ (2.4 GHz)
       │
       ▼
Received by other device → demodulated
       │
       ▼
Morse sequence decoded → character displayed on LCD
```

**Morse timing standard followed:**

| Element | Duration |
|---------|----------|
| Dot (·) | 1T |
| Dash (–) | 3T |
| Space between parts of letter | 1T |
| Space between letters | 3T |
| Space between words | 7T |

---

## 📡 Communication Theory

### Frequency Shift Keying (FSK)

The NRF24L01+ module uses **FSK (Frequency Shift Keying)** — a digital modulation technique where binary data is encoded by switching between two frequencies of a carrier wave:

```
Logic HIGH (1)  →  Higher frequency (f₁)
Logic LOW  (0)  →  Lower frequency (f₀)
Amplitude stays constant throughout
```

This is why FSK is preferred over AM for this application:

| Property | AM | FSK |
|----------|----|-----|
| Noise resistance | Low | High |
| Amplitude variation | Yes | No |
| Signal integrity | Moderate | Strong |
| Real-world usage | Basic radio | Wi-Fi, Bluetooth, NRF24L01+ |

### Baseband Signal Encoding

Each Morse element maps to a binary baseband signal:

```
Dot  (.)  →  Logic HIGH for duration T
Dash (-)  →  Logic HIGH for duration 3T
Space     →  Logic LOW  for duration 7T
```

This binary stream is then FSK-modulated and transmitted wirelessly on the **2.4 GHz ISM band** — license-free and globally available.

---

## 🧪 Proteus Simulation

The entire system was designed and validated in **Proteus** before physical hardware assembly. The simulation confirmed:

- Correct button input handling and debouncing logic
- Accurate Morse encoding and decoding
- Proper LCD output formatting
- NRF24L01+ virtual RF module communication between both devices

<img width="531" height="266" alt="image" src="https://github.com/user-attachments/assets/cca9c773-6255-470b-a3ed-e783fd9ee815" />
.

---

## 🚀 Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) installed
- The following libraries installed in Arduino IDE:
  - `RF24` — for NRF24L01+ communication
  - `LiquidCrystal_I2C` — for the LCD display
  - `SPI` and `Wire` — built-in Arduino libraries

### Install Libraries

In Arduino IDE → **Tools** → **Manage Libraries**, search for and install:
```
RF24
LiquidCrystal I2C
```



### Wiring (per device)

| Pin | Connected To |
|-----|-------------|
| D2 | Dot button |
| D3 | Dash button |
| D4 | Space button |
| D5 | Clear button |
| D6 | Mode button |
| D7 | Dot LED |
| D8 | Dash LED |
| D9 | NRF24L01+ CE |
| D10 | NRF24L01+ CSN |
| A0 | Buzzer |
| A1 | Translate LED |
| A2 | TX mode LED |
| A3 | RX mode LED |
| SDA/SCL | I2C LCD |

---

## 📱 How to Use

1. Power on both devices
2. **Device 1** starts in TX mode, **Device 2** starts in RX mode (LEDs confirm this)
3. On the TX device, press buttons to enter Morse code:
   - `DOT button` → short signal (·)
   - `DASH button` → long signal (–)
   - `SPACE button` → end current letter, add space
   - `SHORT PRESS CLEAR` → clear current Morse sequence
   - `LONG PRESS CLEAR (1 sec)` → delete last decoded character
4. After 1 second of inactivity, the current Morse sequence auto-decodes
5. The decoded character appears on **both** LCDs simultaneously
6. Press `MODE button` to switch TX ↔ RX — the other device switches automatically

---

## 📊 Results

### System Functionality
✅ Bidirectional TX/RX switching with single button press
✅ Real-time Morse input with LED + buzzer feedback
✅ Accurate decoding of all 26 letters and digits 0–9
✅ Auto-decode after 1 second timeout
✅ LCD displays live Morse sequence on line 2, decoded message on line 1
✅ Clear and backspace functions work correctly

### Transmission Accuracy
✅ Symbol-level accuracy was consistently high across all tests
✅ No data loss observed during standard usage
✅ Morse lookup table covers full alphanumeric character set

### Range Performance

| Environment | Stable Range |
|-------------|-------------|
| Indoor (open) | 15–20 meters |
| Indoor (through walls) | 10–15 meters |
| Semi-outdoor | Up to ~30–40 meters (ideal conditions) |

---

## 🔮 Limitations & Future Work

**Current limitations:**
- Range capped at ~40 meters — not suitable for long-distance use
- Manual input speed is limited by the user's Morse proficiency
- No error correction if a symbol is lost during transmission

**Planned improvements:**
- [ ] Replace NRF24L01+ with **ESP8266/ESP32** for Wi-Fi range and internet bridging
- [ ] Add **automatic error correction** (CRC or ACK-based)
- [ ] Implement **keyboard input** instead of manual dot/dash buttons
- [ ] Add **OLED display** for larger, clearer message output
- [ ] Build an **Android app** for wireless control and message display
- [ ] Extend Morse table to support **punctuation and special characters**

---

## 👥 Team & Contributions

**Supervised by:** Dr. Fathy El-Mesery — Department of Communication, Bani Suef University
**Supervised by:** Dr. Mohamed Faisal — Department of Communication, Bani Suef University


| Member | Role |
|--------|------|
| **Mohamed Baleegh** | **Arduino C++ programming (transmitter & receiver code), FSK signal logic, Morse encoding/decoding implementation, dynamics & timing calculations** |
| Mohamed Omar | Hardware assembly, circuit wiring, component testing |
| Omar Ahmed | Research, documentation, Proteus simulation setup |

> **Mohamed Baleegh** was responsible for the entire software implementation — writing both the transmitter and receiver Arduino sketches, implementing the Morse lookup table, the auto-decode timeout logic, bidirectional mode switching, and all wireless RF communication logic using the RF24 library.

---

## 📚 References

- Technology UK. *Digital Modulation – Part One.* https://www.technologyuk.net/telecommunications/telecom-principles/digital-modulation-part-one.shtml
- SigIDWiki. *Morse Code (CW).* https://www.sigidwiki.com/wiki/Morse_Code_(CW)
- EEEguide. *Principles of Communication Systems.* https://www.eeeguide.com/principles-of-communication-systems/
- International Journal of Research. (2020). *History of Morse Code.* https://internationaljournalofresearch.com/2020/07/22/history-of-morse-code/
- Britannica. *Telegraph.* https://www.britannica.com/technology/telegraph
- Proakis, J.G. & Salehi, M. (2014). *Modern Digital and Analog Communication Systems* (4th Edition). Pearson.

---

<p align="center">Built as part of the Communication Systems course — Electronics & Communications Engineering, Bani Suef University | 2026</p>
