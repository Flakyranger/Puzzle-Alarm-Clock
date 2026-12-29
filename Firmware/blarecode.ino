#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <WiFi.h>

#define TFT_SCLK D9
#define TFT_MOSI D10
#define TFT_RST  -1
#define TFT_DC   D4
#define TFT_CS   D5

class MyST7789 : public Adafruit_ST7789 {
public:
  MyST7789(int8_t cs, int8_t dc, int8_t mosi, int8_t sclk, int8_t rst)
    : Adafruit_ST7789(cs, dc, mosi, sclk, rst) {}
  void setOffsets(uint8_t col, uint8_t row) {
    _colstart = _colstart2 = col;
    _rowstart = _rowstart2 = row;
  }
};

MyST7789 tft(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

void show(const char* big, const char* small) {
  tft.setTextSize(5);
  tft.setCursor(22, 6);
  tft.printf("%-8s", big);      // pad to 8 characters
  tft.setTextSize(2);
  tft.setCursor(10, 56);
  tft.printf("%-21s", small);
}

const int BTN[4] = {D0, D1, D2, D3};
bool lastState[4] = {HIGH, HIGH, HIGH, HIGH};
unsigned long lastChange[4] = {0, 0, 0, 0};

int readPress(){
  for (int i=0; i < 4; i++) {
    bool now = digitalRead(BTN[i]);
    if (now != lastState[i] && millis() - lastChange[i] > 30) {
      lastState[i] = now;
      lastChange[i] = millis();
      if (now == LOW) return i+1;
    }
  }
  return 0;
}

const int BUZZER = D7;
bool beeping = false;
unsigned long lastBeep = 0;

const char* WIFI_NAME = "your-network";
const char* WIFI_PASS = "your-password";
const char* TIMEZONE  = "CST6";  // Belize. Florida: "EST5EDT,M3.2.0,M11.1.0"

int alarmH = 7, alarmM = 0;
bool alarmOn = false;
int lastSec = -1, lastMin = -1;

void drawClock(struct tm &t) {
  char big[16], small[32];
  snprintf(big, sizeof(big), "%02d:%02d:%02d", t.tm_hour, t.tm_min, t.tm_sec);
  snprintf(small, sizeof(small), "Alarm %02d:%02d %s", alarmH, alarmM, alarmOn ? "ON" : "OFF");
  show(big, small);
}
enum Mode { CLOCK, SET_HOUR, SET_MINUTE, RINGING };
Mode mode = CLOCK;

const int COMBO[] = {3, 1, 4, 2};   // your secret order
const int COMBO_LEN = 4;
int progress = 0;

void drawSetting() {
  char big[16];
  snprintf(big, sizeof(big), " %02d:%02d", alarmH, alarmM);
  show(big, mode == SET_HOUR ? "Set hour" : "Set minute");
}

void handleSetting(int press) {
  if (press == 0) return;
  int step = 0;
  if (press == 2) step = 1;
  if (press == 3) step = -1;
  // % wraps around: 23 + 1 becomes 0
  if (mode == SET_HOUR) alarmH = (alarmH + step + 24) % 24;
  else                  alarmM = (alarmM + step + 60) % 60;

  if (press == 1) {
    if (mode == SET_HOUR) mode = SET_MINUTE;
    else { mode = CLOCK; alarmOn = true; lastSec = -1; return; }
  }
  drawSetting();
}

void startRinging() {
  mode = RINGING;
  progress = 0;
  show("WAKE UP", "Enter the combo");
}

void handleRinging(int press) {
  if (millis() - lastBeep > 250) {
    lastBeep = millis();
    beeping = !beeping;
    if (beeping) tone(BUZZER, 2700);
    else noTone(BUZZER);
  }
  if (press == 0) return;

  if (press == COMBO[progress]) progress++;
  else if (press == COMBO[0]) progress = 1;  // wrong, but starts a new try
  else progress = 0;

  if (progress == COMBO_LEN) {
    noTone(BUZZER);
    beeping = false;
    mode = CLOCK;
    lastSec = -1;
  }
}

void setup() {
  Serial.begin(115200);
  for (int i=0; i < 4; i++) pinMode(BTN[i], INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
    tft.init(76, 284);
  tft.setOffsets(82, 18);
  tft.invertDisplay(false);
  tft.setRotation(1);           // use 3 if upside down
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE, ST77XX_BLACK);
  show("BLARE", "Connecting...");
    WiFi.begin(WIFI_NAME, WIFI_PASS);
  configTzTime(TIMEZONE, "pool.ntp.org");
}

void loop() {
  int press = readPress();
  struct tm t;
  bool timeOk = getLocalTime(&t, 10);

  // Check once, when the minute changes, so it can't ring again after you solve it
  if (timeOk && t.tm_min != lastMin) {
    lastMin = t.tm_min;
    if (mode == CLOCK && alarmOn && t.tm_hour == alarmH && t.tm_min == alarmM) startRinging();
  }

  switch (mode) {
    case CLOCK:
      if (press == 1) { mode = SET_HOUR; drawSetting(); break; }
      if (press == 4) { alarmOn = !alarmOn; lastSec = -1; }
      if (timeOk && t.tm_sec != lastSec) { lastSec = t.tm_sec; drawClock(t); }
      break;
    case SET_HOUR:
    case SET_MINUTE:
      handleSetting(press);
      break;
    case RINGING:
      handleRinging(press);
      break;
  }
}