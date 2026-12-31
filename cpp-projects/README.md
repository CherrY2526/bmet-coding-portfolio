# BMET C++ Portfolio

Three educational C++17 software projects progressing from basic sensor arithmetic and signal analysis to object-oriented rehabilitation robotics simulation.

| Project | Level | What it demonstrates | Report |
|---|---|---|---|
| [01 — Sensor Calibration Calculator](01_sensor_calibration/) | Minor | Linear interpolation, functions, input validation | [One-page PDF](01_sensor_calibration/01_Sensor_Calibration_Report.pdf) |
| [02 — Biomedical Bench Signal Analyzer](02_signal_analyzer/) | Minor | CSV parsing, vectors, statistics, error handling | [One-page PDF](02_signal_analyzer/02_Signal_Analyzer_Report.pdf) |
| [03 — Rehabilitation Joint Motion Simulator](03_joint_motion_simulator/) | Complex | Classes, feedback control, numerical integration, simulation, CSV export | [One-page PDF](03_joint_motion_simulator/03_Joint_Motion_Simulator_Report.pdf) |

[See sample demonstration results](DEMO.md).

## Getting started

Requires a C++17 compiler (GCC or Clang); there are no third-party C++ libraries. On macOS, run `xcode-select --install` if the command-line developer tools are missing. On Linux, use the system's GCC or Clang compiler. Clone or download the repository and open the `cpp-projects` folder in a terminal.

Run each project from its own directory:

```bash
# 01_sensor_calibration
c++ -std=c++17 calibration.cpp -o calibration
./calibration 500 0 2500 100 1500

# 02_signal_analyzer
c++ -std=c++17 signal_analyzer.cpp -o signal_analyzer
./signal_analyzer samples.csv

# 03_joint_motion_simulator
c++ -std=c++17 main.cpp simulator.cpp -o joint_simulator
./joint_simulator --output trajectory.csv
```

Each project includes a README, source code, one-page PDF report, and source-level automated tests. For all tests, from the `cpp-projects` folder:

```bash
bash run_tests.sh
```

All 17 checks passed with GCC in the development workspace. This script requires Bash and a compiler on the PATH; use `CXX=clang++ bash run_tests.sh` to select Clang.

## Scope and limitations

These are AI-assisted educational portfolio prototypes, not validated clinical products. They use fictional training data and a virtual plant model only. Review the implementation, try the examples, and understand the design before describing your work in interviews.

[Return to the full BMET portfolio](../README.md).
