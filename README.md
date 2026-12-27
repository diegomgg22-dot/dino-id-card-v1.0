# Dino ID Card v1.0

A digital engineer ID card built with an ESP32 and a 0.96" OLED display. One button cycles through four screens, and the last one is a QR code that opens my GitHub profile.

![Demo: pressing the button to cycle through the screens](media/demo.gif)

## Screens

| Name | Engineer ID |
|------|-------------|
| ![Name screen](media/screen-1-name.jpg) | ![Engineer ID screen](media/screen-2-id.jpg) |
| **Hobbies** | **GitHub QR** |
| ![Hobbies screen](media/screen-3-hobbies.jpg) | ![GitHub QR screen](media/screen-4-qr.jpg) |

## Materials

| Qty | Component |
|-----|-----------|
| 1 | ESP32 development board (30-pin, USB-C) |
| 1 | 0.96" OLED display (128x64, I2C, SSD1306, yellow/blue) |
| 1 | Push button |
| 2 | 400-point breadboards |
| 6 | Jumper wires |
| 1 | USB-A to USB-C cable |

## Wiring

![Dino ID Card on a breadboard](media/wiring.jpg)

| Component | Pin | ESP32 |
|-----------|-----|-------|
| OLED | GND | GND |
| OLED | VCC | 3V3 |
| OLED | SCL | D22 |
| OLED | SDA | D21 |
| Button | Leg 1 | D4 |
| Button | Leg 2 (diagonal) | GND |

The button needs no external resistor because it uses the ESP32's internal pull-up (`INPUT_PULLUP`).

## How it works

- **Navigation:** the code detects the moment the button is pressed, then moves to the next screen with `(pantalla + 1) % TOTAL`, which wraps back to the first one.
- **Debounce:** a 30 ms delay in the loop keeps one press from counting as several.
- **QR code:** a 25x25 grid of ones and zeros. Two nested loops draw each `1` as a black 2x2 pixel square on a white background.

## How to run it

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Add ESP32 support by following [Espressif's guide](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html).
3. Install the **Adafruit SSD1306** library and accept its dependencies.
4. Open `dino-id-card-v1.0.ino`, select **ESP32 Dev Module** and your port, and upload.

## Troubleshooting

Problems I ran into while building this:

- **Arduino IDE 2.3.11 crashed on startup (CachyOS + Hyprland).** It ended with `SIGSEGV` before showing a window. Running it through XWayland fixed it: `/opt/arduino-ide/arduino-ide --ozone-platform=x11`.
- **`'LED_BUILTIN' was not declared in this scope`.** The generic ESP32 board does not define it. For the Blink test, I added `#define LED_BUILTIN 2`.
- **Unreadable symbols in the Serial Monitor.** Its speed must match `Serial.begin(115200)`.
- **The top of the screen is always yellow.** This OLED has a fixed yellow band and a blue area, so it cannot be changed in code.

## What I learned

- Drawing and centering text on a 128x64 pixel grid
- Reading a button and detecting a single press
- Using nested loops to draw a pattern
- Publishing a project with Git and GitHub

## Next steps

- 3D printed case
- Battery power
- A second version with a 2.4" color TFT display

## Credits

I built this project with guidance from Claude, an AI assistant. It provided code skeletons, hints and explanations, generated the QR pattern, and helped write this README. I assembled the circuit, completed the code, and tested it on the hardware.
