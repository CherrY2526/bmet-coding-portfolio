#include "calibration.hpp"
#include <iomanip>
#include <iostream>
#include <string>

double number(const char* text) {
    std::size_t end = 0;
    const std::string value(text);
    const double result = std::stod(value, &end);
    if (end != value.size() || !std::isfinite(result))
        throw std::invalid_argument("Enter a finite numeric value.");
    return result;
}

int main(int argc, char** argv) {
    if (argc != 6) {
        std::cerr << "Usage: calibration low_mV low_deg high_mV high_deg reading_mV\n";
        return 1;
    }
    try {
        auto model = calibration::fit({number(argv[1]), number(argv[2])},
                                      {number(argv[3]), number(argv[4])});
        double reading = number(argv[5]);
        std::cout << std::fixed << std::setprecision(3)
                  << "Fictional angle-sensor calibration | training only\n"
                  << "Slope: " << model.slope << " deg/mV\n"
                  << "Intercept: " << model.intercept << " deg\n"
                  << "Estimated angle: " << model.estimate(reading) << " deg\n";
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
