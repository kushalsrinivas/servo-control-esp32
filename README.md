# ESP32 Dual Servo Auto-Sweep Controller

Autonomous dual servo controller with real-time visual feedback. Watch two servos perform smooth, synchronized sweeping motions with a beautiful TFT display interface showing live positions and directions.

## 📋 Overview

This project demonstrates precision servo control with visual feedback. Features:
- **Dual Servo Control**: Independent X and Y axis servos
- **Auto-Sweep Mode**: Continuous ping-pong motion within safe range
- **Real-time Visualization**: Bar graphs, servo arm positions, and status display
- **Radial Matrix Boot Animation**: Unique expanding animation effect
- **Live Statistics**: Current angles, directions, and motion indicators

Perfect for:
- Pan-tilt camera platforms
- Robotic arm testing
- Servo testing and calibration
- Learning servo control programming
- Visual servo demonstrations
- Art installations

## ✨ Features

### Servo Control
- **Dual Axis**: Independent X and Y servo control
- **Auto-Sweep**: Autonomous ping-pong motion between limits
- **Safe Ranges**: Configurable min/max limits (default 60°-120°)
- **Smooth Motion**: 3° per update for fluid movement
- **Asymmetric Speed**: Y-axis intentionally 20% slower for interesting patterns

### Visual Interface
- **Live Angle Display**: Shows exact servo positions in degrees
- **Bar Graphs**: Visual representation of position in range
- **Servo Arm Visualization**: Animated servo arm showing rotation
- **Direction Indicators**: FWD/REV for each axis
- **Status Colors**: Color-coded information for easy reading

### Boot Animation
- **Radial Matrix Effect**: Characters expand outward from center
- **Implosion Fade**: Unique collapsing effect
- **SERVO V2 Logo**: Glitch effect branding
- **Boot Sequence**: Initialization messages

## 🔧 Hardware Requirements

### Components
- **ESP32 Development Board** (ESP32-WROOM-32 or similar)
- **Two Servo Motors** (standard hobby servos, 4.8-6V)
  - SG90, MG90S, or similar
  - 0-180° rotation range
  - Recommended: Metal gear servos for durability
- **ST7735 Display** (1.8", 128x160)
- **External 5V Power Supply** for servos (important!)
- **Jumper wires**
- **Breadboard**
- **USB cable** for ESP32 power and programming

### Power Requirements

**⚠️ CRITICAL**: Servos must be powered separately!

```
Power Setup:
┌────────────────────────────────┐
│ USB (5V) → ESP32               │
│                                │
│ External 5V → Servo VCC pins   │
│               ├─ Servo X VCC   │
│               └─ Servo Y VCC   │
│                                │
│ Common GND ←─ ESP32 GND        │
│           ├─ Servo X GND       │
│           ├─ Servo Y GND       │
│           └─ External 5V GND   │
└────────────────────────────────┘
```

**Why separate power?**
- Servos draw significant current (up to 1A each under load)
- ESP32 can't supply enough current for reliable operation
- Prevents brownouts and ESP32 resets
- Eliminates servo jitter from power fluctuations

### Wiring Diagrams

#### Servo Connections
```
Servo X → ESP32
─────────────────
Signal → GPIO 25
VCC    → External 5V
GND    → Common GND

Servo Y → ESP32
─────────────────
Signal → GPIO 26
VCC    → External 5V
GND    → Common GND
```

#### ST7735 Display (Software SPI)
```
ST7735 Display → ESP32
─────────────────────────
VCC    → 3.3V
GND    → Common GND
SDA    → GPIO 23  (MOSI)
SCK    → GPIO 18  (SCLK)
CS     → GPIO 5
AO/DC  → GPIO 21
RST    → GPIO 4
LED    → 3.3V (backlight)
```

#### Complete Wiring Summary
```
ESP32 Connections:
├─ GPIO 25 → Servo X Signal (orange/yellow wire)
├─ GPIO 26 → Servo Y Signal (orange/yellow wire)
├─ GPIO 23 → Display SDA/MOSI
├─ GPIO 18 → Display SCK
├─ GPIO 5  → Display CS
├─ GPIO 21 → Display DC
├─ GPIO 4  → Display RST
├─ 3.3V    → Display VCC, LED
└─ GND     → Common ground (display + servos + external power)

External 5V Power:
├─ +5V → Servo X VCC (red wire)
├─ +5V → Servo Y VCC (red wire)
└─ GND → Common ground
```

**⚠️ Important**: 
- Use **external 5V** for servos (not ESP32 pin!)
- Connect ALL grounds together (common ground)
- Use 3.3V for display only
- Servo signal wires are 3.3V logic compatible

## 💻 Software Requirements

### Arduino IDE Setup

1. **Install ESP32 Board Support**
   - Open Arduino IDE → `File` → `Preferences`
   - Add to "Additional Board Manager URLs":
     ```
     https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
     ```
   - Go to `Tools` → `Board` → `Board Manager`
   - Search "ESP32" and install "esp32 by Espressif Systems"

2. **Install Required Libraries**
   
   Via `Sketch` → `Include Library` → `Manage Libraries`:
   - **ESP32Servo** (by Kevin Harrington & John K. Bennett)
   - **Adafruit GFX Library** (by Adafruit)
   - **Adafruit ST7735 and ST7789 Library** (by Adafruit)

### Board Configuration
- **Board**: ESP32 Dev Module
- **Upload Speed**: 921600
- **Flash Frequency**: 80MHz
- **Flash Size**: 4MB
- **Partition Scheme**: Default
- **Port**: Select your ESP32 COM port

## 📦 Installation

1. **Wire Everything**: Follow wiring diagrams carefully
2. **Connect External 5V**: Ensure servos have separate power
3. **Connect Common Ground**: Critical for proper operation
4. **Open** `servo.ino` in Arduino IDE
5. **Select** your ESP32 board and COM port
6. **Click Upload**
7. **Watch** the servos sweep autonomously!

## 🎮 Usage

### Starting the System

1. **Power on external 5V supply** (servos)
2. **Connect ESP32 USB** (powers ESP32 and display)
3. **Watch boot animation**:
   - Radial matrix expanding effect
   - "SERVO V2" logo with glitch
   - Boot sequence messages
4. **Auto-sweep begins** immediately
5. **Monitor display** for live feedback

### Understanding the Display

```
┌────────────────────────────────┐
│ SERVO CONTROL LIVE             │
│ MODE: AUTO SWEEP               │
├────────────────────────────────┤
│ X: 085°  [████████░] 🔴       │
│                     ┌──┐       │
│                     │ ╱│ Servo │
│                     └──┘ Viz   │
├────────────────────────────────┤
│ Y: 095°  [█████████░] 🔵      │
│                     ┌──┐       │
│                     │─ │ Servo │
│                     └──┘ Viz   │
├────────────────────────────────┤
│ STATUS:                        │
│   X Dir: FWD                   │
│   Y Dir: REV                   │
└────────────────────────────────┘
```

### Display Elements

**Header Section**:
- Title: "SERVO CONTROL LIVE"
- Mode: "AUTO SWEEP"

**Servo X (Red)**:
- Current angle in degrees
- Position bar graph (60°-120° range)
- Visual servo arm representation
- Shows rotation visually

**Servo Y (Blue)**:
- Current angle in degrees
- Position bar graph (60°-120° range)
- Visual servo arm representation
- Shows rotation visually

**Status Section**:
- X Direction: FWD (forward) or REV (reverse)
- Y Direction: FWD or REV
- Indicates sweep direction for each axis

### Serial Monitor Output

Open Serial Monitor at 115200 baud to see:
```
Servo Auto Control (ST7735) starting
Screen dimensions: 160 x 128
Servos initialized!
Auto sweep mode active
X: 90 deg, Y: 90 deg
X: 93 deg, Y: 89 deg
X: 96 deg, Y: 87 deg
...
```

### Motion Behavior

**Auto-Sweep Pattern**:
- Both servos start at 90° (center)
- X-axis sweeps: 60° → 120° → 60° → ...
- Y-axis sweeps: 120° → 60° → 120° → ...
- X moves 3° per 20ms = fast
- Y moves 2.4° per 20ms = 20% slower

**Creates interesting Lissajous-like patterns!**

## ⚙️ Configuration & Customization

### Servo Range Limits
```cpp
const int SERVO_MIN = 60;    // Minimum safe angle
const int SERVO_MAX = 120;   // Maximum safe angle
const int SERVO_CENTER = 90; // Center position

// Adjust for your servo's safe range
const int AUTO_MIN = 60;     // Auto-sweep minimum
const int AUTO_MAX = 120;    // Auto-sweep maximum
```

**⚠️ Warning**: Most servos physically limit to 0-180°, but mechanisms may have mechanical limits. Test carefully!

### Motion Speed
```cpp
const float AUTO_SPEED = 3.0;            // Degrees per update
const unsigned long AUTO_UPDATE_MS = 20; // Update interval

// Faster motion
const float AUTO_SPEED = 5.0;            // 5° per 20ms
const unsigned long AUTO_UPDATE_MS = 10; // Every 10ms

// Slower motion
const float AUTO_SPEED = 1.0;            // 1° per 20ms
const unsigned long AUTO_UPDATE_MS = 50; // Every 50ms
```

### Symmetric vs Asymmetric
```cpp
// Current (Y is slower)
autoPosY += autoDirY * AUTO_SPEED * 0.8;  // 80% speed

// Make symmetric (same speed)
autoPosY += autoDirY * AUTO_SPEED * 1.0;  // 100% speed

// More variation
autoPosY += autoDirY * AUTO_SPEED * 0.5;  // 50% speed
```

### Servo Pins
```cpp
#define SERVO_X_PIN 25   // Change to your preference
#define SERVO_Y_PIN 26   // Change to your preference
```

### Display Colors
```cpp
// In drawBar() and drawServoVisual() calls
drawBar(..., ST77XX_RED, ...);    // X-axis red
drawBar(..., ST77XX_BLUE, ...);   // Y-axis blue

// Change to your preference
drawBar(..., ST77XX_GREEN, ...);  // Green
drawBar(..., ST77XX_CYAN, ...);   // Cyan
```

## 🛠️ Troubleshooting

### Servos Don't Move
**Solutions**:
1. **Check power**: Servos MUST have external 5V supply
2. **Verify common ground**: Connect all GND together
3. **Check signal wires**: Orange/yellow wires to GPIO 25, 26
4. **Test servos**: Try with separate simple sketch
5. **Check library**: Ensure ESP32Servo library installed
6. **Verify range**: Make sure 60-120° is within servo limits

### Servos Jitter/Twitch
**Causes**:
- Insufficient power supply
- Poor connections
- Interference on signal lines

**Solutions**:
1. Use **higher capacity power supply** (2A+ recommended)
2. Add **capacitor** (100-470µF) across servo power lines
3. Use **shorter signal wires** (<30cm if possible)
4. Keep signal wires **away from power wires**
5. Use **quality servos** (cheap servos jitter more)

### ESP32 Resets Randomly
**Causes**:
- Brownout due to servo power draw
- Shared power supply overload

**Solutions**:
1. **Critical**: Use separate power for servos
2. Never power servos from ESP32 pins!
3. Use quality USB cable for ESP32
4. Check all connections

### Servo Position Drifts
**Causes**:
- Accumulated angle errors
- Servo gear slippage

**Solutions**:
```cpp
// Add position constraints in updateAuto()
autoPosX = constrain(autoPosX, AUTO_MIN, AUTO_MAX);
autoPosY = constrain(autoPosY, AUTO_MIN, AUTO_MAX);
```

### Display Issues
See display troubleshooting in other project READMEs

## 📚 Understanding Servo Control

### How Servos Work

**PWM Signal**:
- Servos use Pulse Width Modulation (PWM)
- Signal period: 20ms (50Hz)
- Pulse width determines position:
  - 1.0ms → 0° (full left)
  - 1.5ms → 90° (center)
  - 2.0ms → 180° (full right)

**ESP32Servo Library**:
- Handles PWM generation automatically
- `servo.write(angle)` converts angle to pulse width
- Manages multiple servos on different pins
- Hardware PWM channels for smooth operation

### Servo Types

**Standard Hobby Servos**:
- 180° rotation (most common)
- 0.1-0.2 second response time
- 4.8-6V operating voltage
- Examples: SG90, MG90S, MG996R

**Continuous Rotation Servos**:
- Rotate continuously like a motor
- Speed controlled instead of position
- Not suitable for this project

**Digital Servos**:
- Higher update rate (200-300Hz)
- More holding torque
- Better for precision applications

## 📊 Performance

### Specifications
- **Update Rate**: 50Hz (every 20ms)
- **Motion Speed**: 3°/20ms = 150°/second
- **Angular Resolution**: 1° (determined by servo)
- **CPU Usage**: Minimal (~5%)
- **Power Draw**: 
  - ESP32 + Display: ~150mA from USB
  - Servos: 100-500mA each (external supply)

### Typical Load Current
- **Idle**: 100mA per servo
- **Moving (no load)**: 200mA per servo
- **Under mechanical load**: 500-1000mA per servo
- **Stalled**: 1A+ per servo (avoid!)

## 🎯 Applications

### Robotics
- **Pan-Tilt Camera**: X-axis pan, Y-axis tilt
- **Sensor Positioning**: Lidar, ultrasonic, etc.
- **Robotic Arm**: Joint control
- **Antenna Tracking**: Point at moving target

### Testing & Calibration
- Servo range testing
- Mechanical limits finding
- Load testing
- Servo selection/comparison

### Art & Displays
- Kinetic sculptures
- Interactive installations
- Animated displays
- Attention-grabbing demos

### Education
- Learn servo control programming
- Understand PWM signals
- Practice timing and coordination
- Visualize motion control

## 🚀 Future Enhancements

Potential additions:
- [ ] Button control mode (manual positioning)
- [ ] WiFi remote control interface
- [ ] Save/load motion patterns
- [ ] Record and playback motions
- [ ] Multiple motion patterns (circle, figure-8, etc.)
- [ ] Touch screen control (if using touch display)
- [ ] Speed adjustment via buttons
- [ ] IMU feedback (close-loop control)
- [ ] Joystick control
- [ ] Preset positions

### Example: Add Manual Control

```cpp
// Add buttons
#define BUTTON_X_UP 32
#define BUTTON_X_DOWN 33
#define BUTTON_Y_UP 34
#define BUTTON_Y_DOWN 35

void setup() {
    // ... existing setup ...
    pinMode(BUTTON_X_UP, INPUT_PULLUP);
    pinMode(BUTTON_X_DOWN, INPUT_PULLUP);
    pinMode(BUTTON_Y_UP, INPUT_PULLUP);
    pinMode(BUTTON_Y_DOWN, INPUT_PULLUP);
}

void loop() {
    if (digitalRead(BUTTON_X_UP) == LOW) {
        angleX = min(angleX + 1, SERVO_MAX);
        servoX.write(angleX);
    }
    // ... similar for other buttons ...
}
```

## 📖 Resources

### Documentation
- [ESP32Servo Library](https://github.com/madhephaestus/ESP32Servo)
- [Servo Control Tutorial](https://learn.adafruit.com/adafruit-arduino-lesson-14-servo-motors)
- [ESP32 LEDC PWM](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/peripherals/ledc.html)

### Servo Information
- [How Servos Work](https://learn.sparkfun.com/tutorials/hobby-servo-tutorial)
- [Servo Torque Ratings](https://www.pololu.com/category/23/rc-servos)
- [Choosing the Right Servo](https://www.servocity.com/servo-technical-information)

## 📝 Version History

- **V2.0**: Auto-sweep with visual feedback
  - Dual servo autonomous control
  - Real-time display interface
  - Radial matrix boot animation
  - Bar graphs and servo arm visualization
  - Direction indicators

## 📄 License

This project is provided for educational and maker purposes. Feel free to modify and share!

## 🙏 Credits

Built using:
- ESP32 Arduino Core by Espressif
- ESP32Servo library by Kevin Harrington
- Adafruit GFX and ST7735 libraries

---

**Watch your servos dance!** 🤖🎯🔄

