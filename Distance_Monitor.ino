#include <Wire.h>

// Set to 0 if you do NOT have the DHT11 / DHT library
#define USE_DHT 1
#if USE_DHT
#include <DHT.h>
#endif

#define BL 0x08
#define EN 0x04
#define RS 0x01

byte lcdAddr = 0x27;
byte backlight = BL;
const int trig = 9;
const int echo = 10;
const float maxDist = 500.0;
const int buzzer = 8;
const int ledPin = 7;
const int dhtPin = 6;
int alarmDist = 50;
const int knob = A1;
int lastKnob = -100;

// Buttons: ON/OFF = D2, PAUSE = D3, MODE = D4, RESET = D5
const int btnPin[4] = {2, 3, 4, 5};
#define B_ONOFF 0
#define B_PAUSE 1
#define B_MODE  2
#define B_RESET 3

bool btnLast[4] = {HIGH, HIGH, HIGH, HIGH};
bool btnFlag[4] = {false, false, false, false};
unsigned long btnTime[4] = {0, 0, 0, 0};

void pollButtons() {
  for (byte i = 0; i < 4; i++) {
    bool b = digitalRead(btnPin[i]);
    if (btnLast[i] == HIGH && b == LOW && millis() - btnTime[i] > 250) {
      btnTime[i] = millis();
      btnFlag[i] = true;
    }
    btnLast[i] = b;
  }
}

void clearFlags() {
  for (byte i = 0; i < 4; i++) btnFlag[i] = false;
}

bool anyFlag() {
  for (byte i = 0; i < 4; i++) if (btnFlag[i]) return true;
  return false;
}

// Custom characters: 0 = heart, 1 = smiley
byte heart[8]  = {0x00, 0x0A, 0x1F, 0x1F, 0x0E, 0x04, 0x00, 0x00};
byte smiley[8] = {0x00, 0x0A, 0x0A, 0x00, 0x11, 0x0E, 0x00, 0x00};

// LCD (I2C, no library)
void expWrite(byte d) {
  Wire.beginTransmission(lcdAddr);
  Wire.write(d | backlight);
  Wire.endTransmission();
}

void pulseEn(byte d) {
  expWrite(d | EN);
  delayMicroseconds(1);
  expWrite(d & ~EN);
  delayMicroseconds(50);
}

void write4(byte nib, byte rs) {
  byte d = (nib << 4) | rs;
  expWrite(d);
  pulseEn(d);
}

void sendByte(byte v, byte rs) {
  write4(v >> 4, rs);
  write4(v & 0x0F, rs);
}

void lcdCmd(byte c) {
  sendByte(c, 0);
  if (c <= 2) delay(2);
}

void lcdInit() {
  delay(50);
  write4(0x03, 0); delay(5);
  write4(0x03, 0); delay(5);
  write4(0x03, 0); delay(1);
  write4(0x02, 0);
  lcdCmd(0x28);
  lcdCmd(0x0C);
  lcdCmd(0x06);
  lcdCmd(0x01);
  delay(2);
}

void lcdSetCursor(byte col, byte row) {
  lcdCmd(0x80 | (col + (row ? 0x40 : 0x00)));
}

void lcdPrint(const char *s) {
  while (*s) sendByte(*s++, RS);
}

void lcdClear() {
  lcdCmd(0x01);
}

void createChar(byte loc, byte *data) {
  lcdCmd(0x40 | ((loc & 7) << 3));
  for (byte i = 0; i < 8; i++) sendByte(data[i], RS);
  lcdCmd(0x80);
}

void typeText(byte col, byte row, const char *s, int ms) {
  lcdSetCursor(col, row);
  while (*s) {
    sendByte(*s++, RS);
    delay(ms);
  }
}

void findLcd() {
  for (byte a = 0x20; a <= 0x3F; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      lcdAddr = a;
      return;
    }
  }
}

// Distance sensor
unsigned long readEcho() {
  digitalWrite(trig, LOW);  delayMicroseconds(2);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);

  unsigned long start = micros();
  while (digitalRead(echo) == LOW) {
    if (micros() - start > 8000UL) return 0;
  }
  unsigned long t0 = micros();
  while (digitalRead(echo) == HIGH) {
    if (micros() - t0 > 30000UL) return 0;
  }
  return micros() - t0;
}

// DHT11 (temperature and humidity)
float tempC = 25.0;
int humid = -1;
unsigned long lastDht = 0;
#if USE_DHT
DHT dht(dhtPin, DHT11);
#endif

void readDht() {
#if USE_DHT
  if (millis() - lastDht < 2500) return;
  lastDht = millis();
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) tempC = t;
  if (!isnan(h)) humid = (int)h;
#endif
}

float getDistance() {
  float sum = 0;
  int count = 0;
  for (int i = 0; i < 3; i++) {
    unsigned long t = readEcho();
    if (t > 0) {
      float d = t * ((331.3 + 0.606 * tempC) / 10000.0) / 2;
      if (d <= maxDist) {
        sum += d;
        count++;
      }
    }
    for (int k = 0; k < 40; k++) { pollButtons(); delay(1); }
  }
  if (count == 0) return -1;
  return sum / count;
}
