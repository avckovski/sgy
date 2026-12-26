#ifndef WATCH_FACE_H
#define WATCH_FACE_H

#include <Watchy.h>

class WatchFace : public Watchy {
  using Watchy::Watchy;

public:
  void drawWatchFace() override;

  // Swiss German time phrase, word-wrapped for the time area (Latin-1 strings).
  struct TimeLayout {
    static const int MAX_LINES = 4;
    int count = 0;
    String lines[MAX_LINES];
    bool fits = true; // false if it needed more lines or wider lines than available
  };
  TimeLayout layoutTimeString(int hour24, int minute);

private:
  void drawTimeString(); // upper two thirds
  void drawLogo();       // lower third
  void drawFooter();     // bottom line: time, weekday + date, battery %
};

#endif
