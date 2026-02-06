# Robot Mobilny (Mobile Robot)

A Raspberry Pi Pico based mobile robot project featuring IR remote control and an autonomous "obstacle avoidance" mode using ultrasonic sensors.

## Features
- **Dual Mode**: Switch between manual IR control and autonomous driving.
- **IR Control**: Drive the robot using a standard NEC protocol IR remote.
- **Autonomous Mode**: Avoids obstacles using three HC-SR04 ultrasonic sensors (Front, Left, Right).
- **USB Logging**: Real-time debugging via USB Serial (`printf`).

## Project Structure
The project has been refactored into a modular structure for better maintainability:

```text
Robot_mobilny/
├── include/              # Header files
│   ├── config.h          # Pin definitions and constants
│   ├── motor.h           # Motor control interface
│   ├── ir_sensor.h       # IR decoder interface
│   └── ultrasonic.h      # Ultrasonic sensor interface
├── src/                  # Source files
│   ├── main.c            # Main robot logic
│   ├── motor.c           # Motor PWM implementation
│   ├── ir_sensor.c       # IR NEC protocol decoder
│   └── ultrasonic.c      # Ultrasonic measurement logic
├── CMakeLists.txt        # Build system configuration
└── pico_sdk_import.cmake # SDK integration
```

## Hardware Setup (Default Pins)
| Component | Function | Pins (GPIO) |
|-----------|----------|-------------|
| **Motors** | Left Motor | IN1: 12, IN2: 13, PWM: 15 |
| | Right Motor | IN1: 10, IN2: 11, PWM: 14 |
| **Sensors** | Front US | Trig: 4, Echo: 5 |
| | Left US | Trig: 2, Echo: 3 |
| | Right US | Trig: 6, Echo: 7 |
| | IR Sensor | Data: 16 |
| **Feedback**| LED | Pin: 25 |

## Building and Running

### Prerequisites
- Raspberry Pi Pico SDK installed.
- CMake and a C compiler (e.g., `arm-none-eabi-gcc`).

### Compilation
1. Create a build directory:
   ```bash
   mkdir build && cd build
   ```
2. Configure the project:
   ```bash
   cmake ..
   ```
3. Build the project:
   ```bash
   make
   ```

The resulting `Robot_mobilny.uf2` file can be copied to your Raspberry Pi Pico.

## Usage
- **Manual Mode**: Use the arrow keys on your IR remote to move.
- **Mode Switch**: Press the designated "Mode Switch" button (default code defined in `config.h`) to toggle Autonomous mode. The onboard LED will light up when Auto-mode is active.
