// temperature_generator.h
#pragma once

#include <random>
#include <cmath>
#include <ctime>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

template<
    double BASE_TEMP = 80.0,
    double NOISE_RANGE = 5.0,
    double SPIKE_CHANCE = 0.05,
    int SPIKE_DURATION = 7
>
class TemperatureGenerator {
private:
    bool in_spike = false;
    int spike_step = 0;
    double spike_peak = 0.0;

    std::mt19937 rng;
    std::uniform_real_distribution<double> noise_dist;
    std::uniform_real_distribution<double> chance_dist;
    std::uniform_real_distribution<double> spike_peak_dist; 

public:
    TemperatureGenerator()
        : rng(static_cast<unsigned int>(std::time(nullptr))),
          noise_dist(-NOISE_RANGE, NOISE_RANGE),
          chance_dist(0.0, 1.0),
          spike_peak_dist(140.0, 170.0)
    {}

    double generate() {
        if (in_spike) {
            double progress = static_cast<double>(spike_step) / (SPIKE_DURATION / 2);
            double temp;

            if (spike_step < SPIKE_DURATION / 2) {
                temp = BASE_TEMP + (spike_peak - BASE_TEMP) * std::sin(progress * (M_PI / 2));
            } else {
                progress = static_cast<double>(spike_step - SPIKE_DURATION / 2) / (SPIKE_DURATION / 2);
                temp = BASE_TEMP + (spike_peak - BASE_TEMP) * std::cos(progress * (M_PI / 2));
            }

            spike_step++;

            if (spike_step >= SPIKE_DURATION) {
                in_spike = false;
                spike_step = 0;
                spike_peak = 0.0;
            }

            return temp;
        } else {
            if (chance_dist(rng) < SPIKE_CHANCE) {
                in_spike = true;
                spike_step = 0;
                spike_peak = spike_peak_dist(rng);
            }

            return BASE_TEMP + noise_dist(rng);
        }
    }
};

