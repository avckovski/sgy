# Desktop mock for the Watchy watch face in ../WatchFace.
#   make            build ./render (fetches library sources on first run)
#   make run        render out/face.png
#   make gallery    render a few sample times/states into out/
#   make sheet      contact sheet of sample times -> out/sheet.png
#   make test       phrase rules + layout of all 1440 minutes
#   make clean

CXX      ?= c++
FACE     := ../WatchFace
TP       := third_party
GFX      := $(TP)/Adafruit-GFX-Library
WATCHY   := $(TP)/Watchy
CXXFLAGS := -std=gnu++20 -DARDUINO=10819 -O1 -g -Wall -Wno-unused-function -Wno-unused-variable \
            -Wno-unused-const-variable -Wno-deprecated-declarations \
            -Ishim -I$(FACE) -I$(GFX)/src -I.
SRCS     := main.cpp mock_watchy.cpp png.cpp $(wildcard $(FACE)/*.cpp) $(GFX)/src/Adafruit_GFX.cpp
OBJS     := $(patsubst %.cpp,build/%.o,$(notdir $(SRCS)))
HDRS     := $(wildcard shim/*.h $(FACE)/*.h) png.h

vpath %.cpp . $(FACE) $(GFX)/src

render: $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: %.cpp $(HDRS) | deps build
	$(CXX) $(CXXFLAGS) -c -o $@ $<

build:
	mkdir -p build out

deps: $(GFX)/src/Adafruit_GFX.cpp $(WATCHY)/src/Watchy.h

$(GFX)/src/Adafruit_GFX.cpp:
	git clone --depth 1 https://github.com/adafruit/Adafruit-GFX-Library.git $(GFX)

$(WATCHY)/src/Watchy.h:
	git clone --depth 1 https://github.com/sqfmi/Watchy.git $(WATCHY)

run: render
	./render

gallery: render
	./render --time 10:09 --date 2026-12-26 -o out/1009.png
	./render --time 00:00 --date 2027-01-01 --steps 0 -o out/midnight.png
	./render --time 23:59 --date 2026-02-28 --battery 3.3 --steps 23456 -o out/low_battery.png
	./render --time 07:30 --date 2026-09-30 --wifi --ble -o out/wifi_ble.png

sheet: render
	./render --sheet --scale 1

test_swisstime: test_swisstime.cpp $(FACE)/SwissTime.cpp $(FACE)/SwissTime.h
	$(CXX) $(CXXFLAGS) -o $@ test_swisstime.cpp $(FACE)/SwissTime.cpp

test: render test_swisstime
	./test_swisstime --check
	./render --check

clean:
	rm -rf build render test_swisstime out

.PHONY: deps run gallery sheet test clean
