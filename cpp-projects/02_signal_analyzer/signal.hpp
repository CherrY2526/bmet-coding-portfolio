#pragma once
#include <algorithm>
#include <cmath>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace signal {
struct Sample { double time_s, voltage_mv; };
struct Stats { std::size_t count; double mean, rms, minimum, maximum, peak_to_peak; };

inline double parse_number(const std::string& field) {
    std::size_t end = 0;
    const double value = std::stod(field, &end);
    if (end != field.size() || !std::isfinite(value) || std::abs(value) > 1e9)
        throw std::invalid_argument("Invalid or out-of-range numeric field");
    return value;
}

inline std::vector<Sample> load(std::istream& input) {
    std::string line;
    auto strip_cr = [](std::string& s) { if (!s.empty() && s.back() == '\r') s.pop_back(); };
    if (!std::getline(input, line)) throw std::invalid_argument("Missing CSV header");
    strip_cr(line);
    if (line != "time_s,voltage_mv") throw std::invalid_argument("Expected header time_s,voltage_mv");
    std::vector<Sample> data;
    std::size_t row = 1;
    while (std::getline(input, line)) {
        ++row;
        strip_cr(line);
        try {
            auto comma = line.find(',');
            if (comma == std::string::npos || line.find(',', comma + 1) != std::string::npos)
                throw std::invalid_argument("Expected two numeric fields");
            Sample s{parse_number(line.substr(0, comma)), parse_number(line.substr(comma + 1))};
            if (s.time_s < 0 || (!data.empty() && s.time_s <= data.back().time_s))
                throw std::invalid_argument("Time must be nonnegative and strictly increasing");
            data.push_back(s);
        } catch (const std::exception& e) {
            throw std::invalid_argument("Row " + std::to_string(row) + ": " + e.what());
        }
    }
    if (input.bad()) throw std::runtime_error("CSV read failed");
    if (data.empty()) throw std::invalid_argument("No samples found");
    return data;
}

inline Stats analyze(const std::vector<Sample>& data) {
    if (data.empty()) throw std::invalid_argument("No samples found");
    double lo = data.front().voltage_mv, hi = lo;
    long double total = 0, squares = 0;
    for (const auto& s : data) {
        double v = s.voltage_mv;
        if (!std::isfinite(v) || std::abs(v) > 1e9)
            throw std::invalid_argument("Invalid sample magnitude");
        lo = std::min(lo, v);
        hi = std::max(hi, v);
        total += v;
        squares += static_cast<long double>(v) * v;
    }
    return {data.size(), static_cast<double>(total / data.size()),
            static_cast<double>(std::sqrt(squares / data.size())), lo, hi, hi - lo};
}
}
