CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS ?= -lGL -lGLU -lglut -lm

TARGET := solar_system_sim
SRCS := src/main.cpp src/texture_loader.cpp src/hud.cpp

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) include/planet.hpp include/texture_loader.hpp include/hud.hpp
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
