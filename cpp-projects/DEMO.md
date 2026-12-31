# Demonstration results

The results below were obtained by compiling and executing each C++17 program in the development workspace. Inputs are fictional and reproducible.

## 01 — Sensor Calibration Calculator

```bash
./calibration 500 0 2500 100 1500
```

| Calculated result | Value |
|---|---:|
| Calibration slope | 0.050 deg/mV |
| Intercept | -25.000 deg |
| Estimated angle at 1,500 mV | 50.000 deg |

The model interpolates between 500 mV / 0° and 2,500 mV / 100°.

## 02 — Biomedical Bench Signal Analyzer

```bash
./signal_analyzer samples.csv
```

| Calculated result | Value |
|---|---:|
| Sample count | 8 |
| Mean | 0.000 mV |
| RMS | 1.414 mV |
| Minimum | -2.000 mV |
| Maximum | 2.000 mV |
| Peak-to-peak | 4.000 mV |

The input represents a synthetic bench signal, not an ECG or patient measurement.

## 03 — Rehabilitation Joint Motion Simulator

```bash
./joint_simulator --output trajectory.csv
./joint_simulator --max-torque 0.5 --output low_torque.csv
./joint_simulator --kp 0 --kd 0 --output baseline.csv
```

![Motion, tracking and control torque from the generated trajectories](03_joint_motion_simulator/demo_trajectory.png)

| Metric | Default | Reduced torque limit | Feedback disabled |
|---|---:|---:|---:|
| Torque limit (N·m) | 2.0 | 0.5 | 2.0 |
| Samples | 1,001 | 1,001 | 1,001 |
| Tracking RMSE (deg) | 9.308 | 12.796 | 40.482 |
| Final absolute error (deg) | 0.000 | 0.000 | 20.000 |
| Peak speed (deg/s) | 202.008 | 130.567 | 0.000 |
| Torque-limited intervals | 22 | 88 | 0 |

Final errors are rounded to three decimals. All three CSVs have 1,001 data rows plus a header. In this simplified model, default feedback tracks the target more closely than the other two conditions by RMSE. A lower maximum torque increases the transient tracking error but also lowers the peak simulated angular speed. These results are numerical demonstrations and do not establish safe torque, speed, or clinical performance.

## Automated tests

| Project | Passed |
|---|---:|
| Sensor calibration | 5 |
| Signal analyzer | 5 |
| Joint simulator | 7 |
| **Total** | **17** |
