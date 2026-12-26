// Renders the watch face in ../WatchFace to a PNG.
//   ./render [--time HH:MM[:SS]] [--date YYYY-MM-DD] [--battery V] [--steps N]
//            [--temp C] [--wifi] [--ble] [--scale N] [--paper] [-o out.png]
//   ./render --check     lay out the time string for all 1440 minutes, report overflows
//   ./render --sheet     contact sheet of sample times (default out/sheet.png)
#include "WatchFace.h"
#include "png.h"
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string>

static void usage() {
  std::fprintf(stderr,
      "usage: render [--time HH:MM[:SS]] [--date YYYY-MM-DD] [--battery V] [--steps N]\n"
      "              [--temp C] [--wifi] [--ble] [--scale N] [--paper] [-o out.png]\n"
      "       render --check | --sheet [-o sheet.png]\n"
      "Defaults: current local time, battery 4.0 V, 4321 steps, scale 2, out/face.png\n");
}

static void setTime(WatchFace &face, const struct tm &t) {
  face.currentTime.Second = t.tm_sec;
  face.currentTime.Minute = t.tm_min;
  face.currentTime.Hour = t.tm_hour;
  face.currentTime.Wday = t.tm_wday + 1; // TimeLib: Sunday = 1
  face.currentTime.Day = t.tm_mday;
  face.currentTime.Month = t.tm_mon + 1;
  face.currentTime.Year = CalendarYrToTm(t.tm_year + 1900);
}

static int checkAll() {
  WatchFace face(watchySettings{});
  int bad = 0, maxLines = 0;
  for (int h = 0; h < 24; h++)
    for (int m = 0; m < 60; m++) {
      WatchFace::TimeLayout t = face.layoutTimeString(h, m);
      maxLines = std::max(maxLines, t.count);
      if (!t.fits) {
        bad++;
        std::printf("does not fit %02d:%02d:", h, m);
        for (int i = 0; i < t.count; i++) std::printf(" [%s]", t.lines[i].c_str());
        std::printf("\n");
      }
    }
  std::printf("%s: 1440 minutes, max %d lines, %d overflow(s)\n", bad ? "FAILED" : "ok", maxLines, bad);
  return bad != 0;
}

static int sheet(std::string out, int scale, bool paper) {
  const int times[][2] = {{3, 0}, {3, 2}, {3, 3}, {3, 5}, {3, 10}, {3, 15}, {3, 20}, {5, 25},
                          {6, 30}, {11, 35}, {3, 40}, {11, 44}, {3, 50}, {3, 55}, {23, 58}, {12, 31}};
  const int cols = 4, rows = 4, gap = 8, S = MockDisplay::WIDTH;
  const int W = (cols * (S + gap) + gap) * scale, H = (rows * (S + gap) + gap) * scale;
  const uint8_t white = paper ? 0xDC : 0xFF, black = paper ? 0x24 : 0x00;
  std::vector<uint8_t> px(W * H, 0x90);
  WatchFace face(watchySettings{});
  for (int i = 0; i < cols * rows; i++) {
    struct tm t = {};
    t.tm_year = 126; t.tm_mon = 11; t.tm_mday = 26;
    t.tm_hour = times[i][0]; t.tm_min = times[i][1]; t.tm_isdst = -1;
    mktime(&t);
    setTime(face, t);
    face.showWatchFace(false);
    int ox = gap + (i % cols) * (S + gap), oy = gap + (i / cols) * (S + gap);
    for (int y = 0; y < S * scale; y++)
      for (int x = 0; x < S * scale; x++)
        px[(oy * scale + y) * W + ox * scale + x] = Watchy::display.isWhite(x / scale, y / scale) ? white : black;
  }
  if (!writeGrayPng(out, W, H, px)) { std::perror(out.c_str()); return 1; }
  std::printf("wrote %s\n", out.c_str());
  return 0;
}

int main(int argc, char **argv) {
  time_t now = time(nullptr);
  struct tm t;
  localtime_r(&now, &t);
  int scale = 2;
  bool paper = false, doCheck = false, doSheet = false;
  std::string out;

  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    auto next = [&]() -> const char * {
      if (i + 1 >= argc) { usage(); std::exit(2); }
      return argv[++i];
    };
    if (a == "--time") {
      t.tm_sec = 0;
      if (std::sscanf(next(), "%d:%d:%d", &t.tm_hour, &t.tm_min, &t.tm_sec) < 2) { usage(); return 2; }
    } else if (a == "--date") {
      int y, m, d;
      if (std::sscanf(next(), "%d-%d-%d", &y, &m, &d) != 3) { usage(); return 2; }
      t.tm_year = y - 1900; t.tm_mon = m - 1; t.tm_mday = d;
    } else if (a == "--battery") mockState.batteryVoltage = std::atof(next());
    else if (a == "--steps") mockState.steps = std::strtoul(next(), nullptr, 10);
    else if (a == "--temp") mockState.weather.temperature = std::atoi(next());
    else if (a == "--wifi") WIFI_CONFIGURED = true;
    else if (a == "--ble") BLE_CONFIGURED = true;
    else if (a == "--scale") scale = std::max(1, std::atoi(next()));
    else if (a == "--paper") paper = true;
    else if (a == "-o") out = next();
    else if (a == "--check") doCheck = true;
    else if (a == "--sheet") doSheet = true;
    else { usage(); return a == "-h" || a == "--help" ? 0 : 2; }
  }
  if (doCheck) return checkAll();
  if (doSheet) return sheet(out.empty() ? "out/sheet.png" : out, scale, paper);
  if (out.empty()) out = "out/face.png";
  t.tm_isdst = -1;
  mktime(&t); // normalise and compute weekday

  WatchFace face(watchySettings{});
  setTime(face, t);
  face.showWatchFace(false);

  const int W = MockDisplay::WIDTH * scale, H = MockDisplay::HEIGHT * scale;
  const uint8_t white = paper ? 0xDC : 0xFF, black = paper ? 0x24 : 0x00;
  std::vector<uint8_t> px(W * H);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++)
      px[y * W + x] = Watchy::display.isWhite(x / scale, y / scale) ? white : black;

  if (!writeGrayPng(out, W, H, px)) { std::perror(out.c_str()); return 1; }
  std::printf("wrote %s (%02d:%02d %04d-%02d-%02d)\n", out.c_str(), t.tm_hour, t.tm_min,
              t.tm_year + 1900, t.tm_mon + 1, t.tm_mday);
  return 0;
}
