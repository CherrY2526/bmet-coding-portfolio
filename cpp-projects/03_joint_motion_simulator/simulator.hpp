#pragma once
#include <cstddef>
#include <iosfwd>
#include <vector>

namespace joint {
constexpr double pi = 3.14159265358979323846;
constexpr double radians(double deg) { return deg * pi / 180.0; }
constexpr double degrees(double rad) { return rad * 180.0 / pi; }

struct Config {
    double kp = 8.0;        // N*m/rad
    double kd = 1.5;        // N*m*s/rad
    double max_torque = 2; // N*m; numerical simulation only
    double inertia = 0.08; // kg*m^2
    double damping = 0.09; // N*m*s/rad
    double dt = 0.01;      // seconds
    double duration = 10;  // seconds
};
struct State { double angle = 0, velocity = 0; }; // rad, rad/s
struct Step {
    double time, target, angle, velocity, torque;
    bool saturated;
};
struct Metrics {
    double rmse_deg, final_error_deg, max_speed_deg_s;
    std::size_t saturated_steps;
};

class JointPlant {
public:
    explicit JointPlant(const Config& config);
    const State& state() const { return state_; }
    void advance(double torque);
private:
    Config config_;
    State state_;
};

class PDController {
public:
    explicit PDController(const Config& config);
    double torque(double target, const State& state, bool& saturated) const;
private:
    Config config_;
};

void validate(const Config& config);
double demo_target(double time);
std::vector<Step> simulate(const Config& config);
Metrics summarize(const std::vector<Step>& steps);
void write_csv(std::ostream& out, const std::vector<Step>& steps);
}
