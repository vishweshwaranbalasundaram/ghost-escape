// LED FACE - Arduino UNO + one MAX7219 8x8 matrix
// Draws the frames sent by face_mirror.py. With no laptop data it blinks by itself.
//
// Wiring: 5V->VCC  GND->GND  D11->DIN  D10->CS  D13->CLK
// Library: LedControl

#include <LedControl.h>

LedControl lc(11, 13, 10, 1);  // DIN, CLK, CS, number of modules

const byte BRIGHTNESS = 1;  // 0-15. Keep it low for filming.
const unsigned long LINK_TIMEOUT = 1500;

const byte FACE_OPEN[8] = {
  B00000000,
  B01100110,
  B01100110,
  B00000000,
  B00000000,
  B00111100,
  B00000000,
  B00000000
};
const byte FACE_BLINK[8] = {
  B00000000,
  B00000000,
  B01100110,
  B00000000,
  B00000000,
  B00111100,
  B00000000,
  B00000000
};

// Packet: 0xA5 0x5A, 8 row bytes, checksum (XOR of the 8 rows)
byte packet[9];
byte state = 0;  // 0 = want 0xA5, 1 = want 0x5A, 2 = reading packet
byte count = 0;
bool linked = false;
unsigned long lastFrame = 0;

void draw(const byte *rows) {
  for (byte r = 0; r < 8; r++) lc.setRow(0, r, rows[r]);
}

void readByte(byte b) {
  if (state == 0) {
    if (b == 0xA5) state = 1;
  } else if (state == 1) {
    if (b == 0x5A) {
      state = 2;
      count = 0;
    } else if (b != 0xA5) {
      state = 0;
    }
  } else {
    packet[count++] = b;
    if (count == 9) {
      state = 0;
      byte sum = 0;
      for (byte i = 0; i < 8; i++) sum ^= packet[i];
      if (sum == packet[8]) {
        draw(packet);
        linked = true;
        lastFrame = millis();
      }
    }
  }
}

void setup() {
  Serial.begin(115200);
  lc.shutdown(0, false);
  lc.setIntensity(0, BRIGHTNESS);
  lc.clearDisplay(0);
}

void loop() {
  while (Serial.available()) readByte(Serial.read());

  if (linked && millis() - lastFrame > LINK_TIMEOUT) linked = false;

  if (!linked) {
    static unsigned long lastIdle = 0;
    if (millis() - lastIdle > 40) {
      lastIdle = millis();
      draw(millis() % 3000 < 150 ? FACE_BLINK : FACE_OPEN);
    }
  }
}
