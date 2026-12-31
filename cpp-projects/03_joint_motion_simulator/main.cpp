#include "simulator.hpp"
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

double number(const std::string& s) {
    std::size_t end = 0;
    double v = std::stod(s, &end);
    if (end != s.size() || !std::isfinite(v)) throw std::invalid_argument("Invalid numeric argument");
    return v;
}
int main(int argc, char** argv) {
    joint::Config config;
    std::string path = "trajectory.csv";
    try {
        for (int i = 1; i < argc; ++i) {
            const std::string arg(argv[i]);
            if (arg == "--help") {
                std::cout << "Usage: joint_simulator [--kp value] [--kd value] [--max-torque value] [--output file.csv]\n";
                return 0;
            }
            if (i + 1 >= argc) throw std::invalid_argument("Missing value for " + arg);
            std::string value(argv[++i]);
            if (arg == "--kp") config.kp = number(value);
            else if (arg == "--kd") config.kd = number(value);
            else if (arg == "--max-torque") config.max_torque = number(value);
            else if (arg == "--output") path = value;
            else throw std::invalid_argument("Unknown option: " + arg);
        }
        auto rows = joint::simulate(config);
        auto metrics = joint::summarize(rows);
        std::ofstream file(path);
        if (!file) throw std::runtime_error("Cannot open output path");
        joint::write_csv(file, rows);
        file.close();
        if (!file) throw std::runtime_error("Could not finish writing CSV");
        std::cout << std::fixed << std::setprecision(3)
                  << "Virtual rehabilitation joint | simulation only\n"
                  << "Samples: " << rows.size() << "\n"
                  << "Tracking RMSE: " << metrics.rmse_deg << " deg\n"
                  << "Final absolute error: " << metrics.final_error_deg << " deg\n"
                  << "Peak angular speed: " << metrics.max_speed_deg_s << " deg/s\n"
                  << "Torque-limited intervals: " << metrics.saturated_steps << "\n"
                  << "Trajectory exported: " << path << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
