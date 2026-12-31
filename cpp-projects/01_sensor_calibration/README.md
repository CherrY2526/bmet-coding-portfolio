# Sensor Calibration Calculator

[Read the one-page project report](01_Sensor_Calibration_Report.pdf).

A small command-line program that fits a two-point linear calibration for a fictional joint-angle sensor. It estimates an angle in degrees from a simulated voltage reading in millivolts.

## Build and run

Use a C++17 compiler (Clang or GCC). From this directory:

```bash
c++ -std=c++17 -Wall -Wextra -pedantic calibration.cpp -o calibration
./calibration 500 0 2500 100 1500
```

Arguments are lower voltage (mV), lower reference (deg), upper voltage (mV), upper reference (deg), and test voltage (mV). Expected output: slope 0.050 deg/mV, intercept -25.000 deg, estimated angle 50.000 deg.

The model is angle = slope × voltage + intercept, where slope = (upper angle - lower angle) / (upper voltage - lower voltage). Each reading must be within the two calibration voltages. The program rejects invalid or nonfinite numbers and zero-width intervals.

## Test

```bash
c++ -std=c++17 -Wall -Wextra -pedantic test_calibration.cpp -o test_calibration
./test_calibration
```

Five automated checks cover the midpoint, endpoints, invalid calibration, extrapolation, and nonfinite values.

## Scope and limitations

Linear interpolation assumes a linear sensor; it does not account for nonlinear response, hysteresis, drift, measurement uncertainty, or device-specific procedures. All example numbers are fictional. This does not perform actual medical-device calibration or authorize clinical use.
