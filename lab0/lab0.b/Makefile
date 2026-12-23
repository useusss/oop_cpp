CXX      := clang++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2

TARGET   := lab0b
SRC      := lab0b.cpp
INPUT    := input.txt
OUTPUT   := output.csv

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET) $(INPUT) $(OUTPUT)

clean:
	rm -f $(TARGET) $(OUTPUT)