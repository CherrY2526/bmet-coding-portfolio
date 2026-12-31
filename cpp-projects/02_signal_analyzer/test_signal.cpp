#include "signal.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

void check(bool condition) {
    if (!condition) throw std::runtime_error("Signal check failed");
}
void rejects(const std::string& text) {
    std::istringstream source(text);
    try { signal::load(source); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("Expected invalid CSV");
}
int main() {
    std::istringstream source("time_s,voltage_mv\r\n0,0\r\n1,2\r\n2,0\r\n3,-2\r\n");
    auto s = signal::analyze(signal::load(source));
    check(s.count == 4 && s.mean == 0 && std::abs(s.rms - std::sqrt(2.0)) < 1e-9
          && s.minimum == -2 && s.maximum == 2 && s.peak_to_peak == 4);
    std::cout << "PASS known waveform and CRLF\n";
    auto single = signal::analyze({{0, -3}});
    check(single.mean == -3 && single.rms == 3 && single.peak_to_peak == 0);
    std::cout << "PASS single negative sample\n";
    rejects("time_s,voltage_mv\n0,1\n0,2\n");
    std::cout << "PASS duplicate timestamp rejection\n";
    rejects("time_s,voltage_mv\n0,nan\n");
    std::cout << "PASS nonfinite value rejection\n";
    rejects("time_s,voltage_mv\n0,1,2\n");
    rejects("time_s,voltage_mv\n0,1oops\n");
    rejects("time_s,voltage_mv\n");
    std::cout << "PASS malformed and empty CSV rejection\n";
}
