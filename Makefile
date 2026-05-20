CXX      ?= clang++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra
LDFLAGS  ?= -lcomctl32 -luser32 -lgdi32 -luuid -lkernel32

TARGET   := solar_elevation_calc
SRCDIR   := src
SRCS     := $(SRCDIR)/main.cpp $(SRCDIR)/solarcalculator.cpp
HEADERS  := $(SRCDIR)/solarcalculator.h

.PHONY: all clean run

all: $(TARGET).exe

$(TARGET).exe: $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) -o $@ $(SRCS) $(LDFLAGS)

clean:
	del /f $(TARGET).exe 2>nul || rm -f $(TARGET).exe

run: $(TARGET).exe
	./$(TARGET).exe
