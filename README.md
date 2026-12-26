# Watchy watch face

```
WatchFace/            Arduino sketch: open WatchFace.ino in the Arduino IDE
  WatchFace.ino       setup()/loop(): creates the face and calls init()
  WatchFace.h/.cpp    the face: class WatchFace : public Watchy, drawWatchFace()
  settings.h          weather / NTP settings (used on the device only)
  sge_logo.h          generated 1-bit logo bitmap (185x54)
  SwissTime.h/.cpp    time -> Swiss German words ("genau föif vor halbi vieri"), UTF-8 -> Latin-1
  JBMonoBold30.h      generated GFX font with umlauts (JetBrains Mono Bold, 30 px, Latin-1)
assets/               source artwork (sge-logo.svg), fonts/ (JetBrains Mono, OFL license)
tools/pixel_logo.py   pixel-drawn SGE logo -> sge_logo.h (+ assets/sge-logo-pixels.txt)
tools/ttf2gfx.py      TTF -> Adafruit GFX font header incl. Latin-1 (umlauts)
tools/svg2bitmap.py   generic SVG -> drawBitmap header converter (not used for the logo)
mock/                 desktop renderer: compiles WatchFace.cpp against fake hardware, writes a PNG
  shim/               stand-ins for Arduino.h, Print, String, TimeLib, Watchy.h (200x200 1-bit display)
  main.cpp            command-line options -> currentTime, battery, steps, ... -> out/*.png
  third_party/        Adafruit-GFX-Library + Watchy (cloned by make, for real font rendering)
```

## Device (Arduino IDE)
1. Boards Manager: install **esp32** by Espressif; pick board **Watchy**.
2. Library Manager: install **Watchy** (and accept its dependencies).
3. Open `WatchFace/WatchFace.ino`, compile and upload.

## Mock
```
cd mock
make run                                   # -> out/face.png (current time)
./render --time 10:09 --date 2026-12-26 --battery 3.5 --steps 12000 --wifi -o out/x.png
make gallery                               # several sample states into out/
make sheet                                 # 16 sample times in one picture -> out/sheet.png
make test                                  # phrase rules + all 1440 minutes fit in 3 lines
```
Options: `--time HH:MM[:SS] --date YYYY-MM-DD --battery V --steps N --temp C --wifi --ble --scale N --paper -o file`.

Only use in `drawWatchFace()` what the mock provides: the display's Adafruit_GFX API, `currentTime`,
`getBatteryVoltage()`, `sensor.getCounter()`, `getWeatherData()`, `WIFI_CONFIGURED`, `BLE_CONFIGURED`.
If you need more of the Watchy API, add it to `mock/shim/Watchy.h`.

## Regenerating the logo
Downsampling the SVG gives uneven 2-3 px strokes, so the logo is drawn by hand on a pixel grid:
11x16 px glyphs with 3 px vertical / 2 px horizontal strokes, 14 px letter pitch, 19 px line pitch, and a 1 px cross outline.
Edit a glyph in `tools/pixel_logo.py` and run
```
tools/pixel_logo.py --preview mock/out/sge_logo_preview.png
```

## Time string font
GFX fonts only cover ASCII, so the time font is generated with umlauts (Latin-1, 0x20..0xFF):
```
tools/ttf2gfx.py assets/fonts/JetBrainsMono-Bold.ttf 30 WatchFace/JBMonoBold30.h --name JBMonoBold30
```
Strings are written as UTF-8 in the code and converted with `utf8ToLatin1()` before printing.
30 px is the largest size where the longest phrase ("genau föif vor halbi zwölfi") fits in
3 lines of 180 px; `make test` checks this for every minute.

## License
MIT, see [LICENSE](LICENSE). Font: SIL Open Font License 1.1. The SGE logo is not covered by the MIT license.
