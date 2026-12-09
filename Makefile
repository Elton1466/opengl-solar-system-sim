CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -Werror -Wshadow -Wconversion -Iinclude
SAN_FLAGS ?= -std=c++17 -g -O1 -Wall -Wextra -Wpedantic -Werror -Wshadow -fsanitize=address,undefined -Iinclude
LDFLAGS ?= -lGL -lGLU -lglut -lm

TARGET := solar_system_sim
CORE_SRCS := src/bmp_image.cpp src/simulation.cpp
APP_SRCS := src/main.cpp src/texture_loader.cpp src/hud.cpp
HEADERS := include/planet.hpp include/bmp_image.hpp include/simulation.hpp include/texture_loader.hpp include/hud.hpp

TEST_DIR := build/tests
TEST_BINS := $(TEST_DIR)/test_bmp_image $(TEST_DIR)/test_simulation

.PHONY: all test verify-assets run clean

all: $(TARGET)

$(TARGET): $(CORE_SRCS) $(APP_SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE_SRCS) $(APP_SRCS) -o $(TARGET) $(LDFLAGS)

$(TEST_DIR):
	mkdir -p $(TEST_DIR)

$(TEST_DIR)/test_bmp_image: $(CORE_SRCS) tests/test_bmp_image.cpp $(HEADERS) | $(TEST_DIR)
	$(CXX) $(SAN_FLAGS) $(CORE_SRCS) tests/test_bmp_image.cpp -o $@ -lm

$(TEST_DIR)/test_simulation: $(CORE_SRCS) tests/test_simulation.cpp $(HEADERS) | $(TEST_DIR)
	$(CXX) $(SAN_FLAGS) $(CORE_SRCS) tests/test_simulation.cpp -o $@ -lm

test: $(TEST_BINS) $(TARGET)
	@for bin in $(TEST_BINS); do ./$$bin || exit 1; done
	./$(TARGET) --verify-assets

verify-assets: $(TARGET)
	./$(TARGET) --verify-assets

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(TARGET) build *.o
