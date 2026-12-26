#include <Watchy.h>

MockState mockState;
MockRTC Watchy::RTC;
MockDisplay Watchy::display;
int guiState = 0;
int menuIndex = 0;
BMA423 sensor;
bool WIFI_CONFIGURED = false;
bool BLE_CONFIGURED = false;
bool USB_PLUGGED_IN = false;

uint32_t BMA423::getCounter() { return mockState.steps; }

void Watchy::drawWatchFace() {
  display.fillScreen(GxEPD_BLACK);
  display.setFont(&DSEG7_Classic_Bold_53);
  display.setTextColor(GxEPD_WHITE);
  display.setCursor(5, 53 + 60);
  if (currentTime.Hour < 10) display.print("0");
  display.print(currentTime.Hour);
  display.print(":");
  if (currentTime.Minute < 10) display.print("0");
  display.println(currentTime.Minute);
}
