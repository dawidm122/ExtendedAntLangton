#pragma once

#include <random>
#include <algorithm>
#include <iostream>

#define NOMINMAX
#include <windows.h>

#include "FileOppener.h"

constexpr int MIN_RAND_VAL = -100;
constexpr int MAX_RAND_VAL = 100;

// Definicja dostêpnych rozk³adów
enum class Distribution {
    Uniform = 0,
    Binomial = 1,
    Geometric = 2,
    Poisson = 3
};

class RandGen {
public:
    static int getRandVal(Distribution distType = Distribution::Uniform) {
        return generate(distType, MIN_RAND_VAL, MAX_RAND_VAL);
    }

    static int getRandValInRange(int min, int max, Distribution distType = Distribution::Uniform) {
        return generate(distType, min, max);
    }

private:
    static std::mt19937& getEngine(void) {
        thread_local static std::mt19937 gen(std::random_device{}());
        return gen;
    }

    static int generate(Distribution distType, int min, int max) {
        auto& gen = getEngine();

        switch (distType) {
        case Distribution::Uniform: {
            std::uniform_int_distribution<> dist(min, max);
            return dist(gen);
        }
        case Distribution::Binomial: {
            int trials = std::max(1, max - min);
            double p = 0.5;
            std::binomial_distribution<> dist(trials, p);
            return dist(gen) + min;
        }
        case Distribution::Geometric: {
            double p = 0.5;
            std::geometric_distribution<> dist(p);
            return dist(gen) + min;
        }
        case Distribution::Poisson: {
            double lambda = static_cast<double>(min + max) / 2.0;
            lambda = std::max(1.0, lambda); // UPEWNIENIE: oba argumenty typu double
            std::poisson_distribution<> dist(lambda);
            return dist(gen);
        }
        default:
            return 0;
        }
    }
};