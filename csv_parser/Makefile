CXX       := clang++
CXXFLAGS  := -std=c++17 -Wall -Wextra -Wpedantic -O2

GTEST_DIR := /opt/homebrew/opt/googletest
GTEST_INC := -I$(GTEST_DIR)/include
GTEST_LIB := -L$(GTEST_DIR)/lib -lgtest -lgtest_main -pthread

APP       := csv_parser
TESTS     := csv_tests

.PHONY: all run test clean

all: $(APP)

$(APP): csv_parser.cpp csv_parser.h
	$(CXX) $(CXXFLAGS) csv_parser.cpp -o $(APP)

$(TESTS): test.cpp csv_parser.h
	$(CXX) $(CXXFLAGS) $(GTEST_INC) test.cpp $(GTEST_LIB) -o $(TESTS)

run: $(APP)
	./$(APP) test.csv

test: $(TESTS)
	./$(TESTS)

clean:
	rm -f $(APP) $(TESTS)