# ATmega32 Dual-MCU Sensor Monitoring System (UART Communication)

A two-microcontroller embedded system built on **ATmega32**, where a **Sender Node** acquires sensor data (temperature via LM35, light intensity via LDR) and transmits it over **UART** to a **Receiver Node**, which displays real-time readings on an **LCD**, controls a **fan** based on temperature, and supports a **freeze/continue display** feature via an interrupt-driven push button.

Designed and simulated entirely in **Proteus**, with firmware structured using a layered **HAL (Hardware Abstraction Layer)** and **MCAL (Microcontroller Abstraction Layer)** architecture.

---

## 🧩 System Overview

| Node | Role |
|------|------|
| **Sender Node** | Reads LM35 (temperature) and LDR (light) via ADC, processes readings, transmits data over UART every 1 second (via Timer Interrupt) |
| **Receiver Node** | Receives UART data, displays it on LCD, controls fan relay/output above 29°C, handles freeze-display button interrupt |

---

## ✨ Features

- 🌡️ **Temperature Sensing** — LM35 analog sensor read via ADC on the Sender node.
- 💡 **Light Intensity Sensing** — LDR readings converted from raw ADC values into readable luminescence levels using a custom conversion function.
- 🔄 **UART Communication** — Reliable serial link between two ATmega32 MCUs for real-time data transfer.
- ⏱️ **Timer-Based Updates** — A Timer interrupt on the Sender triggers data transmission and processing every 1 second, ensuring consistent real-time updates.
- 🖥️ **LCD Display (Receiver)** — Displays live temperature and luminescence readings.
- 🌀 **Automatic Fan Control** — Fan turns ON automatically when temperature exceeds **29°C**.
- ⏸️ **Freeze Display Button** — A falling-edge, interrupt-driven push button on the Receiver toggles between:
  - **Continue Updating** *(default state)* — LCD keeps refreshing with live data.
  - **Freeze** — LCD output is locked/frozen regardless of incoming sensor changes.
  
  Implemented via external interrupt that toggles a `button_flag` on each falling edge.
- 🏗️ **Layered Firmware Architecture** — Built with separate **MCAL** (Microcontroller Abstraction Layer: ADC, UART, Timer, GPIO, Interrupts) and **HAL** (Hardware Abstraction Layer: LM35, LDR, LCD, Fan, Button) layers for modularity and reusability.

---

## 🛠️ Hardware & Tools

- **Microcontrollers:** 2x ATmega32
- **Sensors:** LM35 (Temperature), LDR (Light)
- **Output:** 16x2 LCD, Fan (via relay/transistor), UART link
- **Input:** Push Button (freeze/continue toggle)
- **Simulation Software:** Proteus ISIS
- **IDE / Toolchain:** Atmel Studio / AVR-GCC (Embedded C)

---

## 🏗️ Architecture

```
┌───────────────────────────┐        UART        ┌───────────────────────────┐
│        SENDER NODE        │ ──────────────────► │       RECEIVER NODE       │
│                            │                     │                            │
│  App Layer                │                     │  App Layer                │
│  ├─ Temp Processing        │                     │  ├─ Fan Control (>29°C)   │
│  └─ Luminescence Mapping   │                     │  └─ Freeze/Continue Logic │
│                            │                     │                            │
│  HAL: LM35, LDR            │                     │  HAL: LCD, Fan, Button     │
│  MCAL: ADC, UART, Timer,   │                     │  MCAL: UART, GPIO,         │
│        GPIO                │                     │        External INT        │
└───────────────────────────┘                     └───────────────────────────┘
```

---

## ⚙️ How It Works

### Sender Node
1. Reads raw ADC values from **LM35** and **LDR**.
2. Converts LDR ADC readings into human-readable luminescence values using a dedicated mapping function.
3. A **Timer interrupt** fires every **1 second**, triggering sensor reads and UART transmission.
4. Sends formatted sensor data over UART to the Receiver node.

### Receiver Node
1. Receives sensor data via UART.
2. Updates the LCD with the latest temperature and luminescence readings — unless the display is frozen.
3. Continuously checks temperature: if it exceeds **29°C**, the fan output is turned **ON** automatically.
4. A push button connected to an external interrupt pin toggles a `button_flag` on every **falling edge**:
   - `button_flag = 0` → **Continue Updating** *(default)*
   - `button_flag = 1` → **Freeze** current LCD output, ignoring new sensor updates until toggled again.

---

## 📁 Repository Structure

```
├── Sender_Node/          # Firmware source code for the Sender ATmega32 (LM35 + LDR + UART TX)
├── Receiver_Node/        # Firmware source code for the Receiver ATmega32 (UART RX + LCD + Fan + Button)
├── Proteus_Simulation/   # Proteus project files (.pdsprj)
│   ├── Sender.pdsprj     # Labeled "Sender" in schematic
│   └── Receiver.pdsprj   # Labeled "Receiver" in schematic
└── README.md
```

> 📝 **Note:** Additional wiring and setup instructions are documented directly inside the Proteus simulation file(s), where the two ATmega32 MCUs are labeled **Sender** and **Receiver** respectively.

---

## ▶️ Getting Started

1. Clone this repository.
2. Open the Proteus project file(s) under `Proteus_Simulation/`.
3. Load the compiled `.hex` files onto the **Sender** and **Receiver** ATmega32 chips in the schematic.
4. Run the simulation.
5. Observe:
   - LCD updating every second with temperature and light readings.
   - Fan turning on above 29°C.
   - Pressing the push button freezes/unfreezes the LCD display.

---

## 🔮 Possible Improvements

- Add checksum/error detection to the UART protocol for more robust communication.
- Display a "Frozen" indicator icon/message on the LCD when freeze mode is active.
- Log sensor history to EEPROM for later retrieval.

---

## 📜 License

This project is open-source — feel free to use, modify, and build upon it.
