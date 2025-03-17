CXX			= clang++
CXXFLAGS	= -std=c++20 -O2
LDFLAGS		= -shared

TARGET	= TemperatureSim.dll
SRC		= temperature_generator.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

