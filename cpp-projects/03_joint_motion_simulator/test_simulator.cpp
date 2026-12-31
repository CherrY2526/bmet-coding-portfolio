#include "simulator.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <stdexcept>

void check(bool condition) {
    if (!condition) throw std::runtime_error("Simulator check failed");
}
int main() {
    joint::Config c;
    joint::JointPlant plant(c);
    joint::PDController controller(c);
    bool limited = true;
    check(controller.torque(0, plant.state(), limited) == 0 && !limited);
    plant.advance(0);
    check(plant.state().angle == 0 && plant.state().velocity == 0);
    std::cout << "PASS equilibrium\n";
    check(controller.torque(joint::radians(60), plant.state(), limited) == c.max_torque && limited);
    check(controller.torque(joint::radians(-60), plant.state(), limited) == -c.max_torque && limited);
    std::cout << "PASS symmetric torque clamp\n";
    auto rows = joint::simulate(c);
    check(rows.size() == 1001 && rows.front().time == 0 && rows.back().time == 10);
    check(rows[99].target == 0 && rows[100].target == joint::radians(60)
          && rows[500].target == joint::radians(20));
    std::cout << "PASS time grid and setpoint transitions\n";
    auto m = joint::summarize(rows);
    check(m.final_error_deg < 0.1 && m.rmse_deg < 20 && m.saturated_steps > 0
          && std::isfinite(m.max_speed_deg_s));
    check(std::all_of(rows.begin(), rows.end(), [&](const joint::Step& r) {
        return std::abs(r.torque) <= c.max_torque;
    }));
    std::cout << "PASS default trajectory and torque bounds\n";
    auto zero = c; zero.kp = 0; zero.kd = 0;
    check(std::abs(joint::summarize(joint::simulate(zero)).final_error_deg - 20) < 1e-9);
    std::cout << "PASS disabled controller baseline\n";
    bool rejected = false;
    try { auto bad = c; bad.dt = 0; joint::simulate(bad); }
    catch (const std::invalid_argument&) { rejected = true; }
    check(rejected);
    std::cout << "PASS invalid timestep rejection\n";
    std::ostringstream out;
    joint::write_csv(out, rows);
    std::string csv = out.str();
    check(csv.rfind("time_s,target_deg,angle_deg,velocity_deg_s,applied_torque_nm,saturated\n", 0) == 0);
    check(std::count(csv.begin(), csv.end(), '\n') == 1002);
    std::cout << "PASS CSV export header and record count\n";
}
