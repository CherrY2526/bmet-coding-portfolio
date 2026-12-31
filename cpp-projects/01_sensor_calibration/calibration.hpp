#pragma once
#include <cmath>
#include <initializer_list>
#include <stdexcept>

namespace calibration {
struct Point { double input_mv, reference; };
struct Model {
    double slope, intercept, min_mv, max_mv;

    double estimate(double mv) const {
        // Do not silently extrapolate outside the calibration interval.
        if (!std::isfinite(mv) || mv < min_mv || mv > max_mv)
            throw std::invalid_argument("Reading must be within the calibration interval.");
        return slope * mv + intercept;
    }
};

inline Model fit(Point low, Point high) {
    for (double x : {low.input_mv, low.reference, high.input_mv, high.reference})
        if (!std::isfinite(x)) throw std::invalid_argument("Calibration points must be finite.");
    if (high.input_mv <= low.input_mv)
        throw std::invalid_argument("Upper input must exceed lower input.");
    // Bounds keep intermediate values well within representable range.
    for (double x : {low.input_mv, low.reference, high.input_mv, high.reference})
        if (std::abs(x) > 1e9) throw std::invalid_argument("Calibration magnitude exceeds 1e9.");
    double slope = (high.reference - low.reference) / (high.input_mv - low.input_mv);
    double intercept = low.reference - slope * low.input_mv;
    if (!std::isfinite(slope) || !std::isfinite(intercept))
        throw std::invalid_argument("Calibration cannot be represented.");
    return {slope, intercept, low.input_mv, high.input_mv};
}
}
