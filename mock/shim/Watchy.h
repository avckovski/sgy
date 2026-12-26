// Desktop stand-in for the Watchy library's Watchy.h.
// Mirrors the public API a watch face uses; hardware calls are no-ops and
// sensor values come from MockState (set by the renderer's command line).
#pragma once
#include <Arduino.h>
#include <TimeLib.h>
#include <Adafruit_GFX.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include "../third_party/Watchy/src/DSEG7_Classic_Bold_53.h"

#define WATCHY_LIB_VER "1.4.14-mock"
#define HOUR_12_24 24
#define RTC_DATA_ATTR

// GxEPD2 colour constants
#define GxEPD_BLACK 0x0000
#define GxEPD_DARKGREY 0x7BEF
#define GxEPD_LIGHTGREY 0xC618
#define GxEPD_WHITE 0xFFFF

// 200x200 1-bit e-paper framebuffer with the GxEPD2_BW calls watch faces use.
class MockDisplay : public Adafruit_GFX {
public:
  static constexpr int16_t WIDTH = 200, HEIGHT = 200;
  MockDisplay() : Adafruit_GFX(WIDTH, HEIGHT) { clear(true); }

  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    // apply rotation like GxEPD2
    switch (getRotation()) {
      case 1: std::swap(x, y); x = WIDTH - x - 1; break;
      case 2: x = WIDTH - x - 1; y = HEIGHT - y - 1; break;
      case 3: std::swap(x, y); y = HEIGHT - y - 1; break;
    }
    if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT) return;
    // GxEPD2_BW: white and light grey become white, everything else black
    white_[y * WIDTH + x] = (color == GxEPD_WHITE || color == GxEPD_LIGHTGREY);
  }

  bool isWhite(int x, int y) const { return white_[y * WIDTH + x]; }
  void clear(bool white) { std::fill(std::begin(white_), std::end(white_), white); }

  // GxEPD2 API used by Watchy; nothing to do on desktop
  void init(uint32_t = 0, bool = true, uint16_t = 10, bool = false) {}
  void setFullWindow() {}
  void setPartialWindow(int16_t, int16_t, int16_t, int16_t) {}
  void firstPage() {}
  bool nextPage() { return false; }
  void display() override {}
  void display(bool) {}
  void hibernate() {}
  void powerOff() {}

private:
  bool white_[WIDTH * HEIGHT];
};

class BMA423 {
public:
  uint32_t getCounter();
  bool resetStepCounter() { return true; }
  int16_t getTemperature() { return 21; }
  uint8_t direction() { return 0; }
};

class MockRTC {
public:
  void init() {}
  void read(tmElements_t &) {} // currentTime is set by the renderer
  void set(tmElements_t) {}
  void config(String) {}
  uint8_t temperature() { return 21; }
};

typedef struct weatherData {
  int8_t temperature;
  int16_t weatherConditionCode;
  bool isMetric;
  String weatherDescription;
  bool external;
  tmElements_t sunrise;
  tmElements_t sunset;
} weatherData;

typedef struct watchySettings {
  String cityID;
  String lat;
  String lon;
  String weatherAPIKey;
  String weatherURL;
  String weatherUnit;
  String weatherLang;
  int8_t weatherUpdateInterval;
  String ntpServer;
  int gmtOffset;
  bool vibrateOClock;
} watchySettings;

// Values the mock "hardware" reports. Set from main.cpp.
struct MockState {
  float batteryVoltage = 4.0f;
  uint32_t steps = 4321;
  weatherData weather{21, 800, true, "Clear", false, {}, {}};
};
extern MockState mockState;

class Watchy {
public:
  static MockRTC RTC;
  static MockDisplay display;
  tmElements_t currentTime{};
  watchySettings settings;

  explicit Watchy(const watchySettings &s) : settings(s) {}
  virtual ~Watchy() = default;

  void init(String = "") {}
  void deepSleep() {}
  float getBatteryVoltage() { return mockState.batteryVoltage; }
  uint8_t getBoardRevision() { return 20; }
  void vibMotor(uint8_t = 100, uint8_t = 20) {}
  virtual void handleButtonPress() {}
  bool connectWiFi() { return false; }
  weatherData getWeatherData() { return mockState.weather; }

  void showWatchFace(bool partialRefresh) {
    display.setFullWindow();
    drawWatchFace();
    display.display(partialRefresh);
  }
  virtual void drawWatchFace(); // default: plain time, like the library
};

extern int guiState;
extern int menuIndex;
extern BMA423 sensor;
extern bool WIFI_CONFIGURED;
extern bool BLE_CONFIGURED;
extern bool USB_PLUGGED_IN;
