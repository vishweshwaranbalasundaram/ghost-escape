# Ghost Escape 👻

**Live demo:** https://ghost-escape-dusky.vercel.app

A pixel ghost lives inside your laptop screen. Pinch him with your bare hand, drag him off the edge, and he jumps into a real 8×8 LED matrix sitting beside it. Pinch near the edge again to pull him back.

It runs live, using a webcam, a browser page and an Arduino UNO.

![The ghost is pinched, dragged off the screen, and appears in the LED matrix](images/demo.gif)

*Simulated preview, made from the app's own screen and LED output.*

<!-- Add your real video here: edit this file on GitHub, drag the clip in, then delete this line. -->

## What he does

**On screen**
- Floats around in front of a wall of LEDs that light up as he passes
- Swings and kicks when you carry him
- Can be carried or thrown off the edge

**Inside the matrix**
- Bursts in and looks around, confused
- Knocks on the glass, panics, then falls asleep
- Wakes up and looks at you when your hand comes close

| Held | Escaping | Inside the matrix |
| --- | --- | --- |
| ![Ghost held by a pinch](images/held.png) | ![Ghost breaking into pixels at the screen edge](images/escape.png) | ![Ghost on the LED matrix](images/inside.png) |

## How it works

```mermaid
flowchart LR
    A[Webcam] --> B[MediaPipe<br>hand tracking]
    B --> C[Ghost behaviour<br>in the browser]
    C --> D[Three.js<br>3D scene]
    C --> E[Web Serial<br>over USB]
    E --> F[Arduino UNO]
    F --> G[MAX7219<br>8×8 matrix]
```

1. MediaPipe finds your thumb and index fingertips. When they come close together, that counts as a pinch.
2. The page decides what the ghost is doing: floating, held, leaving, in the matrix or returning.
3. The 3D ghost and the LED ghost are drawn from the same 8×8 pixel sprite, so he looks like the same character in both places.
4. The page sends each LED frame to the Arduino over USB, and the Arduino draws it.

## Hardware

| Part | Details |
| --- | --- |
| Arduino UNO R3 or compatible | ATmega328P, 5V |
| MAX7219 LED matrix | 8×8, 5-pin input |
| USB cable | Type-A to Type-B, with data |
| 5 jumper wires | |
| Laptop with a webcam | |

### Wiring

![Wiring diagram](images/wiring.png)

| Arduino UNO | MAX7219 | Wire in the diagram |
| --- | --- | --- |
| 5V | VCC | Yellow |
| GND | GND | Black |
| D11 | DIN | Blue |
| D10 | CS | Red |
| D13 | CLK | Green |

Connect to the **DIN** side of the module, not DOUT. Unplug the USB cable before changing any wires.

## Setup

### 1. Arduino

1. Open `led_face/led_face.ino` in the Arduino IDE.
2. Install **LedControl** from the Library Manager.
3. Select **Arduino UNO** and your port, then upload.

The matrix should show a face that blinks every 3 seconds. This means the wiring is correct.

### 2. Web page

You need Python (for the local server), Chrome or Edge on a computer, and an internet connection. From the project folder:

```bash
python -m http.server 8000 --bind 127.0.0.1
```

On Windows, use `py` if `python` doesn't work. Then open <http://localhost:8000/ghost_escape.html>.

### 3. Play

![The app with its control panel](images/panel.png)

1. Try dragging the ghost with your mouse first. The preview in the corner shows what the matrix will show.
2. Click **Turn on hand tracking** and allow the camera.
3. Close the Arduino Serial Monitor, click **Connect the Arduino** and pick your port.
4. Place the matrix beside the right edge of your laptop, or press **S** if it's on the left.

## Controls

| Key | Action |
| --- | --- |
| `H` | Hide or show the panel |
| `F` | Full screen |
| `S` | Switch the matrix between left and right |
| `C` | Change the on-screen colour to match your LEDs |
| `R` | Rotate the matrix image |
| `M` | Flip the matrix image |
| `Space` | Test the jump without using your hand |

## Tuning

These values are near the top of the script in `ghost_escape.html`:

| Setting | Default | Effect |
| --- | --- | --- |
| `PINCH_ON` | 0.30 | Higher makes him easier to grab |
| `PINCH_OFF` | 0.45 | Higher makes him harder to drop by accident |
| `REACH` | 0.14 | Higher means less hand movement to reach the edges |
| `EXIT_ZONE` | 0.93 | How far across the screen he jumps out |

LED brightness is `BRIGHTNESS` in `led_face.ino`, from 0 to 15.

## USB protocol

The page sends 11 bytes per frame at 115200 baud:

| Bytes | Content |
| --- | --- |
| 1-2 | Header: `0xA5 0x5A` |
| 3-10 | Eight rows, one byte each, leftmost LED in the highest bit |
| 11 | Checksum: XOR of the eight row bytes |

If no valid frame arrives for 1.5 seconds, the Arduino goes back to its own blinking face.

## Troubleshooting

| Problem | Fix |
| --- | --- |
| Matrix is blank or random | Check DIN, CS and CLK, and that you're on the DIN side |
| Port won't open | Close the Serial Monitor and any other program using the port |
| "This browser can't use USB" | Use Chrome or Edge on a computer |
| Hand tracking fails to load | Check your internet connection and camera permission |
| Hand tracking is jumpy | Put more light on your hand and keep it fully in view |
| Matrix shows the blinking face while playing | Keep the browser tab visible, because hidden tabs pause |

## Privacy

Hand tracking runs in your browser. The page doesn't record your webcam video or upload it.

## Project files

```text
├── ghost_escape.html     The full web app
├── index.html            Opens the app on GitHub Pages
├── images/               Pictures used in this README
├── led_face/
│   └── led_face.ino      Arduino sketch
└── README.md
```

## Built with

[Three.js](https://threejs.org) · [MediaPipe](https://ai.google.dev/edge/mediapipe/solutions/vision/hand_landmarker) · [Web Serial API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Serial_API) · [LedControl](https://github.com/wayoda/LedControl)

## Author

**Vishweshwaran V (Soben)** · [LinkedIn](https://www.linkedin.com/in/vishweshwaran-v-448a393a9) · [Instagram](https://www.instagram.com/creative_efx)
