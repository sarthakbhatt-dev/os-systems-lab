.PHONY: all run clean

CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -O2
TARGET := uptime.out
SRC := uptime.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
