# ESP32 robotic arm

Control a five-servo robotic arm from a phone or laptop browser. The ESP32 creates its own Wi-Fi network and serves the control page, so no router or app is needed.

## Wiring

| Joint | ESP32 pin |
|---|---|
| Base | GPIO 13 |
| Shoulder | GPIO 12 |
| Elbow | GPIO 14 |
| Wrist | GPIO 27 |
| Gripper | GPIO 26 |

Power the servos from a separate supply that can deliver their current, and connect its ground to the ESP32 ground.

GPIO 12 is read at boot to select the flash voltage. If the board does not start or will not flash with the shoulder servo connected, move that signal to another pin.

## Setup

1. In the Arduino IDE, install ESP32 board support and the **ESP32Servo** library.
2. Set your own `AP_PASSWORD` in `robotic_arm/robotic_arm.ino`.
3. Open `robotic_arm/robotic_arm.ino` and upload it.
4. Join the `Robotic-Arm-Control` network and open `http://192.168.4.1`.

## Notes

- All servos move to 90 degrees at power-up. Keep clear of the arm.
- The page starts its sliders at 90 and does not read the arm's position, so reloading it can make the next move jump.
- Anyone who knows the Wi-Fi password can move the arm.
