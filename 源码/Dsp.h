#pragma once
#include <array>
#include <random>
#include <vector>

namespace dsp {
using Signal = std::vector<double>;
using Bits = std::vector<int>;
constexpr double pi = 3.14159265358979323846;
enum class Mod { Ask, Fsk, Psk };
enum class Method { Window, Frequency };
struct Config {
    Mod mod = Mod::Ask;
    Method method = Method::Window;
    int order = 64;
    int window = 2;
    int fs = 8000;
    double bandwidth = 1.0;
};
struct Result {
    std::array<Signal,9> stages;
    Bits bits;
    Signal sampleValues;
    std::array<Signal,2> fskMixed, fskBaseband;
    double threshold;
};
Signal design(const Config&, bool bandpass);
double target(const Config&, bool bandpass, double hz);
double gain(const Signal&, double hz, int fs);
Signal spectrum(const Signal&, int& fftSize);
class Channel {
    Config c;
    Signal low, band;
public:
    explicit Channel(Config cfg);
    Result run(const Bits&, double decibels, bool ebn0, std::mt19937&, bool collect=true) const;
};
}

