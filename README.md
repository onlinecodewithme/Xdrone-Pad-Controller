# Drone Pad Controller

A Arduino-based NEMA 23 stepper motor controller for automated drone landing pad systems. This controller manages the opening and closing of drone pads with precise position control, safety limit switches, and multiple control interfaces.

## Features

- **Precise Motor Control**: NEMA 23 stepper motor with configurable speed (100-10000 steps/sec)
- **Safety System**: Dual proximity sensor limit switches prevent overtravel
- **Dual Control Interface**: 
  - Serial commands via USB/UART
  - Physical button controls
- **Position Feedback**: Real-time status monitoring with limit switch states
- **Holding Torque Control**: Configurable motor holding when stopped
- **Emergency Stop**: Immediate motor stop functionality

## Hardware Requirements

### Components
- Arduino Uno/Nano or compatible microcontroller
- NEMA 23 stepper motor
- Stepper motor driver (A4988, DRV8825, or similar)
- 2x Proximity sensors (for limit switches)
- 3x Push buttons (Direction, Stop, Start)
- Power supply (appropriate for your stepper motor)

### Pin Configuration

| Function | Arduino Pin | Description |
|----------|-------------|-------------|
| Step Pulse | 3 | Stepper motor step signal |
| Direction | 2 | Motor rotation direction |
| Enable | 4 | Motor driver enable/disable |
| Direction Button | 7 | Physical direction toggle |
| Stop Button | 8 | Emergency stop button |
| Start Button | 9 | Physical start button |
| Close Limit | 10 | Proximity sensor - closed position |
| Open Limit | 11 | Proximity sensor - open position |

## Installation

1. **Hardware Setup**:
   - Connect the stepper motor driver to Arduino using the pin configuration above
   - Install proximity sensors at fully open and closed positions
   - Connect control buttons with pull-up resistors (internal pull-ups enabled)
   - Ensure proper power supply for stepper motor

2. **Software Setup**:
   - Upload `Drone_pad_controller.ino` to your Arduino
   - Open Serial Monitor (9600 baud) for command interface
   - Verify limit switches are working with `LIMITS` command

## Usage

### Serial Commands

Connect via Serial Monitor (9600 baud) and use these commands:

| Command | Description | Example |
|---------|-------------|---------|
| `OPEN` | Start opening the pad | `OPEN` |
| `CLOSE` | Start closing the pad | `CLOSE` |
| `STOP` | Stop motor immediately | `STOP` |
| `DIR` | Change direction (motor stays stopped) | `DIR` |
| `STATUS` | Show current motor and limit status | `STATUS` |
| `LIMITS` | Check limit switch states | `LIMITS` |
| `HELP` | Display command reference | `HELP` |
| `HOLD ON/OFF` | Enable/disable holding torque | `HOLD ON` |
| `100-10000` | Set motor speed | `1500` |

### Physical Controls

- **Direction Button (Pin 7)**: Toggle between OPEN/CLOSE direction
- **Stop Button (Pin 8)**: Emergency stop
- **Start Button (Pin 9)**: Start motor in current direction

### Status Messages

The system provides real-time feedback:

- `OPENING` - Pad is opening
- `CLOSING` - Pad is closing  
- `OPEN_COMPLETE` - Pad fully opened (limit reached)
- `CLOSE_COMPLETE` - Pad fully closed (limit reached)
- `STOPPED` - Motor stopped
- `DEVICE ID: DRONE_PAD_CONTROLLER_001` - System ready

## Safety Features

1. **Limit Switch Protection**: Motor automatically stops when limits are reached
2. **Movement Blocking**: Prevents movement beyond safe limits
3. **Emergency Stop**: Immediate motor shutdown via button or serial command
4. **Direction Validation**: Checks limits before allowing movement in each direction

## Configuration

### Speed Settings
- **Range**: 100 - 10,000 microseconds delay between steps
- **Default**: 1500 microseconds
- **Higher values** = slower movement
- **Lower values** = faster movement

### Limit Switch Logic
- **Triggered State**: HIGH (5V)
- **Normal State**: LOW (0V)
- Adjust `checkLimitSwitches()` function if your sensors use opposite logic

## Troubleshooting

### Common Issues

**Motor doesn't move:**
- Check power supply connections
- Verify `LIMITS` command shows both limits as "OK"
- Ensure motor driver enable pin is connected

**Limit switches not working:**
- Test with `LIMITS` command
- Check sensor wiring and power
- Verify sensor trigger distance

**Erratic movement:**
- Check step/direction pin connections
- Reduce speed if steps are being missed
- Ensure stable power supply

**Serial communication issues:**
- Verify 9600 baud rate
- Check USB cable connection
- Try different serial terminal

### Diagnostic Commands

```
STATUS  // Check motor state and limits
LIMITS  // Test proximity sensors
HELP    // Command reference
```

## Technical Specifications

- **Microcontroller**: Arduino Uno/Nano compatible
- **Motor**: NEMA 23 stepper motor
- **Communication**: Serial (9600 baud)
- **Control Voltage**: 5V logic
- **Step Resolution**: Depends on motor driver configuration
- **Speed Range**: 100-10,000 μs step delay

## Development

### Device Identification
- Device ID: `DRONE_PAD_CONTROLLER_001`
- Firmware version embedded in startup messages

### Customization
- Modify pin definitions in the header section
- Adjust speed limits in `checkSerialCommands()`
- Customize limit switch logic in `checkLimitSwitches()`

## License

This project is open source. Please ensure safe operation and proper testing before deployment in any drone system.

## Contributing

When contributing to this project:
1. Test all changes with actual hardware
2. Maintain backward compatibility with existing commands
3. Update documentation for any new features
4. Ensure safety features remain functional

---

**⚠️ Safety Warning**: Always test the system thoroughly before connecting to any drone equipment. Ensure proper emergency stop procedures are in place during operation.
