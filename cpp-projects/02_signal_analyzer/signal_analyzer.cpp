#include "signal.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: signal_analyzer samples.csv\n";
        return 1;
    }
    try {
        std::ifstream file(argv[1]);
        if (!file) throw std::runtime_error("Cannot open input CSV");
        const auto stats = signal::analyze(signal::load(file));
        std::cout << std::fixed << std::setprecision(3)
                  << "Synthetic bench signal | training only\n"
                  << "Samples: " << stats.count << "\n"
                  << "Mean: " << stats.mean << " mV\n"
                  << "RMS: " << stats.rms << " mV\n"
                  << "Minimum: " << stats.minimum << " mV\n"
                  << "Maximum: " << stats.maximum << " mV\n"
                  << "Peak-to-peak: " << stats.peak_to_peak << " mV\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
