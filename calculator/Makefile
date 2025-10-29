CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11
TARGET = calculator
SOURCE = calculator.cpp

$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET)

install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

.PHONY: clean install