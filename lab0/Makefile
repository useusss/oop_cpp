CXX = clang++
CXXFLAGS = -Wall -Wextra -std=c++17

TARGET = main
OBJS = main.o module1.o module2.o module3.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp module1.h module2.h module3.h
	$(CXX) $(CXXFLAGS) -c main.cpp

module1.o: module1.cpp module1.h
	$(CXX) $(CXXFLAGS) -c module1.cpp

module2.o: module2.cpp module2.h
	$(CXX) $(CXXFLAGS) -c module2.cpp

module3.o: module3.cpp module3.h
	$(CXX) $(CXXFLAGS) -c module3.cpp

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean