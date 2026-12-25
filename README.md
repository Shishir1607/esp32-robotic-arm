# ESP32 robotic arm

Control a five-servo robotic arm from a phone or laptop browser. The ESP32 creates its own Wi-Fi network and serves the control page, so no router or app is needed.

<img src="images/arm.webp" width="420" alt="Yellow and black robotic arm standing upright, wired to an ESP32 board">

**[Try the browser demo](https://shishir1607.github.io/#projects/arm)**

## Who did what

This was a team project. I did the electronics, the ESP32 firmware and the web page. A teammate did the mechanical design.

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
- The arm also had a camera for live video. That code is not in this repository.
