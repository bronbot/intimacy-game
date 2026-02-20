# Intimacy Game — M5StickC PLUS2

An intimacy card game for the **M5StickC PLUS2**. Shake the device or press buttons to draw question and trigger ("detonante") cards that spark deep conversations.

## Hardware

- **M5StickC PLUS2** (ESP32-based, 1.14" TFT 135x240, IMU, buzzer, battery)

## Controls

| Action | Result |
|---|---|
| **Shake** or **Button A** (front) | Draw a random question card |
| **Button B** (side) | Draw a random detonante (trigger) card |
| **Button A** (on question screen) | Return to home |
| **Button B** (on detonante screen) | Return to home |

## Content

- **~52 intimacy/vulnerability questions** in Spanish
- **13 detonantes** (action triggers) from the original card game

## Setup & Flashing

### 1. Install Arduino IDE

Download from [arduino.cc](https://www.arduino.cc/en/software) (v2.x recommended).

### 2. Add ESP32 Board Support

1. Go to **File → Preferences**
2. Add to "Additional Board Manager URLs":
   ```
   https://m5stack.oss-cn-shenzhen.aliyuncs.com/resource/arduino/package_m5stack_index.json
   ```
3. Go to **Tools → Board → Boards Manager**, search `M5Stack` and install the M5Stack boards package

### 3. Install Libraries

1. Go to **Sketch → Include Library → Manage Libraries**
2. Search and install: **M5StickCPlus2** (by M5Stack)
   - This pulls in M5Unified and M5GFX as dependencies

No other external libraries are needed — IMU, buzzer, and display are all handled by M5Unified.

### 4. Flash

1. Connect M5StickC PLUS2 via USB-C
2. Select board: **Tools → Board → M5StickC-Plus2** (or M5StickCPlus2)
3. Select the correct COM/serial port
4. Click **Upload**

## Project Structure

```
intimacy_game/
  intimacy_game.ino   — Main Arduino sketch
README.md             — This file
.gitignore            — Arduino/build ignores
```

## License

MIT
