CXX ?= g++
CPPFLAGS ?=
CXXFLAGS ?= -std=c++11 -O2 -Wall -Wextra -Wpedantic
LDFLAGS ?=
BUILD := build

.PHONY: all test clean
all: $(BUILD)/candycrush

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/candycrush: src/main.cpp src/board.hpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp $(LDFLAGS) -o $@

$(BUILD)/board_tests: tests/board_tests.cpp src/board.hpp | $(BUILD)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/board_tests.cpp $(LDFLAGS) -o $@

test: $(BUILD)/candycrush $(BUILD)/board_tests
	./$(BUILD)/board_tests
	python3 tests/smoke.py ./$(BUILD)/candycrush

clean:
	rm -f $(BUILD)/candycrush $(BUILD)/board_tests
