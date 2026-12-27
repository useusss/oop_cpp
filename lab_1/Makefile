CXX       := clang++
CXXFLAGS  := -std=c++17 -Wall -Wextra -Wpedantic -O2
INCLUDES  := -I.

GTEST_DIR    := /opt/homebrew/opt/googletest
GTEST_CFLAGS := -I$(GTEST_DIR)/include
GTEST_LIBS   := -L$(GTEST_DIR)/lib -lgtest -lgtest_main -pthread

BUILD_DIR := build
TARGET    := circularbuffer_tests

LIB_SRC   := CircularBuffer.cpp
TEST_SRC  := test_circularbuffer.cpp
OBJS      := $(BUILD_DIR)/CircularBuffer.o $(BUILD_DIR)/test_circularbuffer.o

.PHONY: all debug test clean

all: $(TARGET)

debug: CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -O0
debug: clean $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ $(GTEST_LIBS) -o $@

$(BUILD_DIR)/CircularBuffer.o: $(LIB_SRC) CircularBuffer.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/test_circularbuffer.o: $(TEST_SRC) CircularBuffer.h | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(GTEST_CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)