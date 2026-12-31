#!/usr/bin/env bash
# Build and test in a temporary directory; leaves the source tree clean.
set -euo pipefail
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
cxx=${CXX:-c++}
flags=(-std=c++17 -Wall -Wextra -Wpedantic -Werror -O2)
echo "01 | Sensor Calibration Calculator"
"$cxx" "${flags[@]}" 01_sensor_calibration/test_calibration.cpp -o "$build/calibration"
"$build/calibration"
echo "02 | Signal Analyzer"
"$cxx" "${flags[@]}" 02_signal_analyzer/test_signal.cpp -o "$build/signal"
"$build/signal"
echo "03 | Joint Motion Simulator"
"$cxx" "${flags[@]}" 03_joint_motion_simulator/test_simulator.cpp 03_joint_motion_simulator/simulator.cpp -o "$build/joint"
"$build/joint"
echo "All 17 checks passed."
