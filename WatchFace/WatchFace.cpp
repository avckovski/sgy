#include "WatchFace.h"
#include "JBMonoBold30.h"
#include "SwissTime.h"
#include "sge_logo.h"

// Layout (200x200 px, 1-bit)
//   y   0..132  time as Swiss German words, up to 3 centred lines
//   y 133..186  SGE logo, 185x54 pixel-drawn (tools/pixel_logo.py), centred
//   y 191..197  footer: time, weekday + date, battery %; built-in 5x7 font, 10 px padding
namespace {
const int16_t PADDING = 10;
const int16_t TIME_AREA_H = 133;
const int16_t TIME_LINE_PITCH = 34; // baseline to baseline
const int16_t TIME_MAX_LINES = 3;
const int16_t LOGO_Y = 133;
const int16_t FOOTER_Y = 191; // top of the 5x7 glyphs
const GFXfont *const TIME_FONT = &JBMonoBold30;
const uint16_t FG = GxEPD_BLACK;
const uint16_t BG = GxEPD_WHITE;
} // namespace

void WatchFace::drawWatchFace() {
  display.fillScreen(BG);
  display.setTextColor(FG);
  display.setTextWrap(false);
  drawTimeString();
  drawLogo();
  drawFooter();
}

WatchFace::TimeLayout WatchFace::layoutTimeString(int hour24, int minute) {
  const char *words[8];
  int n = swissTimeWords(hour24, minute, words, 8);

  display.setFont(TIME_FONT);
  display.setTextSize(1);
  const int16_t maxWidth = display.width() - 2 * PADDING;
  auto width = [&](const String &s) {
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
    return (int16_t)w;
  };

  // greedy word wrap
  TimeLayout t;
  String line;
  for (int i = 0; i < n; i++) {
    String word = utf8ToLatin1(words[i]);
    String candidate = line.length() ? line + " " + word : word;
    if (line.length() && width(candidate) > maxWidth) {
      if (t.count < TimeLayout::MAX_LINES) t.lines[t.count++] = line;
      else t.fits = false;
      line = word;
    } else {
      line = candidate;
    }
  }
  if (line.length()) {
    if (t.count < TimeLayout::MAX_LINES) t.lines[t.count++] = line;
    else t.fits = false;
  }
  if (t.count > TIME_MAX_LINES) t.fits = false;
  for (int i = 0; i < t.count; i++)
    if (width(t.lines[i]) > maxWidth) t.fits = false;
  return t;
}

void WatchFace::drawTimeString() {
  TimeLayout t = layoutTimeString(currentTime.Hour, currentTime.Minute);
  display.setFont(TIME_FONT);

  // Centre the block from the ascender top of the first line to the baseline of the last
  // (descenders ignored, so the text doesn't jump up and down with a "g").
  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds("h", 0, 0, &x1, &y1, &w, &h);
  const int16_t ascent = -y1;
  const int16_t blockH = ascent + (t.count - 1) * TIME_LINE_PITCH;
  int16_t baseline = (TIME_AREA_H - blockH) / 2 + ascent;

  for (int i = 0; i < t.count; i++, baseline += TIME_LINE_PITCH) {
    display.getTextBounds(t.lines[i], 0, baseline, &x1, &y1, &w, &h);
    display.setCursor((display.width() - w) / 2 - x1, baseline);
    display.print(t.lines[i]);
  }
}

void WatchFace::drawLogo() {
  const int16_t x = (display.width() - SGE_LOGO_WIDTH) / 2;
  display.drawBitmap(x, LOGO_Y, sge_logo, SGE_LOGO_WIDTH, SGE_LOGO_HEIGHT, FG);
}

// Rough LiPo discharge curve: battery voltage -> percent.
static int batteryPercent(float v) {
  static const float VOLTS[] = {3.40f, 3.50f, 3.60f, 3.70f, 3.80f, 3.90f, 4.00f, 4.10f, 4.20f};
  static const int PCT[] = {0, 5, 15, 30, 50, 65, 80, 90, 100};
  const int n = sizeof(PCT) / sizeof(*PCT);
  if (v <= VOLTS[0]) return 0;
  for (int i = 1; i < n; i++)
    if (v < VOLTS[i])
      return PCT[i - 1] + (int)((v - VOLTS[i - 1]) / (VOLTS[i] - VOLTS[i - 1]) * (PCT[i] - PCT[i - 1]));
  return 100;
}

// Footer: "10:09        Mäntig 28.12.        85%"
void WatchFace::drawFooter() {
  display.setFont(nullptr); // built-in 5x7 font, cursor = top-left corner
  display.setTextSize(1);
  display.cp437(true);      // so 0x84 is 'ä' in the built-in font

  // Swiss German weekdays; TimeLib Wday: 1 = Sunday
  static const char *const WEEKDAYS[] = {"Sunntig", "M\x84ntig", "Ziischtig", "Mittwuch",
                                         "Dunschtig", "Friitig", "Samschtig"};

  char timeStr[6], dateStr[20], battStr[6];
  snprintf(timeStr, sizeof timeStr, "%02d:%02d", currentTime.Hour, currentTime.Minute);
  snprintf(dateStr, sizeof dateStr, "%s %d.%d.", WEEKDAYS[(currentTime.Wday + 6) % 7],
           currentTime.Day, currentTime.Month);
  snprintf(battStr, sizeof battStr, "%d%%", batteryPercent(getBatteryVoltage()));

  auto textW = [](const char *s) { return (int16_t)(strlen(s) * 6 - 1); }; // 5 px glyph + 1 px gap

  display.setCursor(PADDING, FOOTER_Y);
  display.print(timeStr);
  display.setCursor((display.width() - textW(dateStr)) / 2, FOOTER_Y);
  display.print(dateStr);
  display.setCursor(display.width() - PADDING - textW(battStr), FOOTER_Y);
  display.print(battStr);
}
