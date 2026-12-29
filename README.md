# Tic-Tac-Toe Game
A Tic-Tac-Toe game made using a WS2812B 16x16 RGB LED Matrix, Arduino Nano, & Joystick.

---

## 🚀 How It Works

You can choose to either play PvP (Multiplayer) where you play against someone else or PvB (Singleplayer), where you play against a Bot. You press the built-in pushbutton in the joystick to lock in your choice. There are three different Bots you can play against in PvB. Easy, Medium, & Hard. The Easy Bot chooses random squares available. The Medium Bot tries to find a winning move ON that move, but if there are none, a random square is chosen. The Hard Bot uses the Minimax Algorithm (impossible to beat, at best you can draw), which calculates all the possible ways the game can lead, and chooses the best move possible in its position (leads to win). The Hard Bot will also assume you will make the best move possible. You can control the 16x16 RGB LED Matrix with the potentiometer at initialization. The project is also portable, made possible using a Power MB V2 + Batteries.

### Hardware
- **Development Board:** Arduino Nano
- **Main Components:** WS2812B 16x16 RGB LED Matrix
- **Software:** Arduino IDE

### Cool Features
- Win Sound Effect
- 2 Modes; PvP (Multiplayer) & PvB (Singleplayer)
- Hard Bot (uses the Minimax Algorithm. Impossible to beat)
- Smooth Joystick Control
- Brightness control through potentiometer at initialization
- Portability

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **FastLED** library (version 1.0.6 used).
3. Connect the components according to the wiring diagram (or the simulation, which is easier to read) and pinout table.
5. Open `Tic_Tac_Toe_Game.ino`.
6. Select Arduino Nano (or other, but you'd have to change the wiring for the pins) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

[![Tic-Tac-Toe](Tic-Tac-Toe.png)](Tic-Tac-Toe.png)

Note: **This wiring diagram was made in Wokwi. Since Wokwi doesn't have a Power MB V2 in the actual build, the wiring diagram is an approximation of the physical build but retains the correct wiring and functionality.**

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| WS2812B RGB LED Matrix (16x16) `DIN` | `D6` | Connection |
| WS2812B RGB LED Matrix (16x16) `GND` | `GND` | Ground |
| WS2812B RGB LED Matrix (16x16) `5V` | `5V` | Power |
| WS2812B RGB LED Matrix (16x16) `DOUT` | Leave Disconnected | No Connection |
| Analog Joystick `GND` | `GND` | Ground |
| Analog Joystick `+5V` | `5V` | Power |
| Analog Joystick `VRx` | `A6` | Connection |
| Analog Joystick `VRy` | `A7` | Connection |
| Analog Joystick `SW` | `D2` | Connection |
| Potentiometer `5V` | `5V` | Power |
| Potentiometer `VOUT` | `A0` | Connection |
| Potentiometer `GND` | `GND` | Ground |
| Passive Buzzer `+` | `A2` | Connection |
| Passive Buzzer `-` | `GND` | Ground |

### Schematic

*Schematic coming soon*

---

### 🕹️ Wokwi Simulation

[Click here to open the simulation](https://wokwi.com/projects/484627527649736705)

**Note: The simulation is not completely functional. The available WS2812 Matrix at the time has a different layout from the physical build's matrix, leading to glitched layouts at the menu pages & unaligned joystick movements. The wiring is 100% correct and matches the physical build's, though.**

## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[![Tic-Tac-Toe Game Image](Tic-Tac-Toe_Image.png)](Tic-Tac-Toe_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](https://www.youtube.com/watch?v=wvNpF8Adq8s)

---

## 📁 Repository Contents

- `Tic_Tac_Toe_Game.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `Tic-Tac-Toe_Image.png` — Project photo
- `Tic-Tac-Toe.png` — Wiring Diagram
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- WS2812B 16x16 RGB LED Matrix
- Potentiometer
- Analog Joystick
- Passive Buzzer
- Power MB V2 + Batteries
- Jumper wires

---

## 💡 What I Learned

I learned how to use the WS2812B 16x16 RGB LED Matrix & the Minimax Algorithm. I used the Minimax Algorithm for the Hard Mode Bot, which made it impossible to beat (at best a draw). It analyzed every single possibility the game could lead to, and chose the best move it could make in its position at that time.

---
## 📜 License

This project is licensed under the Apache License 2.0.
