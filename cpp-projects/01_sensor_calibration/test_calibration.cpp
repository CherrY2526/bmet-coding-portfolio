#include "calibration.hpp"
#include <iostream>
#include <limits>
#include <stdexcept>

void check(bool result) {
    if (!result) throw std::runtime_error("Calibration check failed");
}
template<class F> void rejects(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("Expected invalid_argument");
}

int main() {
    auto m = calibration::fit({500, 0}, {2500, 100});
    check(std::abs(m.estimate(1500) - 50) < 1e-9);
    std::cout << "PASS midpoint\n";
    check(std::abs(m.estimate(500)) < 1e-9 && std::abs(m.estimate(2500) - 100) < 1e-9);
    std::cout << "PASS endpoints\n";
    rejects([] { calibration::fit({10, 1}, {10, 2}); });
    std::cout << "PASS duplicate input rejection\n";
    rejects([&] { m.estimate(3000); });
    std::cout << "PASS extrapolation rejection\n";
    rejects([] { calibration::fit({0, 0}, {1, std::numeric_limits<double>::infinity()}); });
    std::cout << "PASS nonfinite input rejection\n";
}
