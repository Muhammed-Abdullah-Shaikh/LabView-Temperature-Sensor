#include "temperature_generator.h"

// Instantiate with default parameters
static TemperatureGenerator<> generator;

extern "C" __declspec(dllexport)
double get_temperature() {
    return generator.generate();
}

