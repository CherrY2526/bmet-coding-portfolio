#include "simulator.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <iomanip>
#include <ostream>
#include <stdexcept>

namespace joint {
void validate(const Config& c) {
    // Deliberate bounds apply only to this numerical model.
    for (double x : {c.kp, c.kd, c.max_torque, c.inertia, c.damping, c.dt, c.duration})
        if (!std::isfinite(x)) throw std::invalid_argument("Parameters must be finite");
    if (c.kp < 0 || c.kp > 50 || c.kd < 0 || c.kd > 5 ||
        c.max_torque <= 0 || c.max_torque > 10 || c.inertia < 0.05 ||
        c.inertia > 1 || c.damping < 0 || c.damping > 1 ||
        c.dt < 0.001 || c.dt > 0.01 || c.duration < 6 || c.duration > 60)
        throw std::invalid_argument("Parameters outside supported model bounds");
    double n = c.duration / c.dt;
    if (std::abs(n - std::round(n)) > 1e-7)
        throw std::invalid_argument("Duration must contain an integer number of time steps");
}
JointPlant::JointPlant(const Config& c) : config_(c) { validate(c); }
void JointPlant::advance(double torque) {
    if (!std::isfinite(torque) || std::abs(torque) > config_.max_torque)
        throw std::invalid_argument("Torque exceeds the configured numerical limit");
    // Semi-implicit Euler: update velocity, then position.
    const double acceleration = (torque - config_.damping * state_.velocity) / config_.inertia;
    state_.velocity += acceleration * config_.dt;
    state_.angle += state_.velocity * config_.dt;
    if (!std::isfinite(state_.angle) || !std::isfinite(state_.velocity))
        throw std::runtime_error("Simulation diverged");
}
PDController::PDController(const Config& c) : config_(c) { validate(c); }
double PDController::torque(double target, const State& state, bool& saturated) const {
    const double requested = config_.kp * (target - state.angle) - config_.kd * state.velocity;
    if (!std::isfinite(requested)) throw std::invalid_argument("Invalid controller state");
    saturated = std::abs(requested) > config_.max_torque;
    return std::clamp(requested, -config_.max_torque, config_.max_torque);
}
double demo_target(double time) {
    // Step changes deliberately demonstrate transient tracking error.
    if (time < 1.0) return 0;
    if (time < 5.0) return radians(60);
    return radians(20);
}
std::vector<Step> simulate(const Config& c) {
    validate(c);
    JointPlant plant(c);
    PDController controller(c);
    const auto count = static_cast<std::size_t>(std::llround(c.duration / c.dt));
    std::vector<Step> steps;
    steps.reserve(count);
    // Each row records state and the torque applied over [time, time+dt).
    for (std::size_t i = 0; i < count; ++i) {
        const double time = static_cast<double>(i) * c.dt;
        auto state = plant.state();
        double target = demo_target(time);
        bool saturated = false;
        double torque = controller.torque(target, state, saturated);
        steps.push_back({time, target, state.angle, state.velocity, torque, saturated});
        plant.advance(torque);
    }
    // Final row captures the endpoint state; no further torque is applied.
    auto state = plant.state();
    steps.push_back({c.duration, demo_target(c.duration), state.angle, state.velocity, 0, false});
    return steps;
}
Metrics summarize(const std::vector<Step>& rows) {
    if (rows.size() < 2) throw std::invalid_argument("No simulation intervals");
    double error_squared = 0, max_speed = 0;
    std::size_t limited = 0;
    for (const auto& row : rows) {
        double error = degrees(row.target - row.angle);
        error_squared += error * error;
        max_speed = std::max(max_speed, std::abs(degrees(row.velocity)));
        if (row.saturated) ++limited;
    }
    return {std::sqrt(error_squared / rows.size()),
            std::abs(degrees(rows.back().target - rows.back().angle)), max_speed, limited};
}
void write_csv(std::ostream& out, const std::vector<Step>& rows) {
    out << "time_s,target_deg,angle_deg,velocity_deg_s,applied_torque_nm,saturated\n"
        << std::fixed << std::setprecision(6);
    for (const auto& s : rows)
        out << s.time << ',' << degrees(s.target) << ',' << degrees(s.angle) << ','
            << degrees(s.velocity) << ',' << s.torque << ',' << (s.saturated ? 1 : 0) << '\n';
    if (!out) throw std::runtime_error("CSV write failed");
}
}
