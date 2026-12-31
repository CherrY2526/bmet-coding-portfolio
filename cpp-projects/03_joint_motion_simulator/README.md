# Rehabilitation Joint Motion Simulator

[Read the one-page project report](03_Joint_Motion_Simulator_Report.pdf).

An object-oriented C++ simulator of a fictional one-axis rehabilitation robot joint. It models motion and feedback control entirely in software and never communicates with hardware.

## Build and run

```bash
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp simulator.cpp -o joint_simulator
./joint_simulator --output trajectory.csv
```

Default simulated target: hold 0° for 1 s, move to 60° at 1 s, then move to 20° at 5 s. The model runs for 10 s at 0.01 s per update. It exports 1,001 timestamped rows including the final state. A previous output at the chosen path will be replaced.

![Simulated reference, tracked angle and torque](demo_trajectory.png)

## Experiment with feedback

```bash
./joint_simulator --max-torque 0.5 --output low_torque.csv
./joint_simulator --kp 0 --kd 0 --output baseline.csv
```

The torque-limit comparison demonstrates the tracking tradeoff in this model. The zero-gain baseline remains at the initial angle. Edit the default model parameters in `simulator.hpp` and rebuild to try a different virtual inertia or damping.

## Design

- `JointPlant` stores angular position and velocity and integrates the rotational equation of motion.
- `PDController` calculates proportional error feedback plus velocity damping.
- `simulate` runs the fixed-step loop, logs control saturation, and generates the trajectory.
- `summarize` calculates angle-tracking RMSE, final absolute error, maximum speed, and number of torque-limited intervals.
- `write_csv` exports the numerical results for independent review.

Internal angles and velocities are radians and radians per second. Reported angles and velocities are converted to degrees and degrees per second.

The model equations are:

```text
requested torque = kp * (target angle - angle) - kd * angular velocity
applied torque   = clamp(requested torque, -max torque, +max torque)
acceleration     = (applied torque - damping * angular velocity) / inertia
next velocity    = velocity + acceleration * dt
next angle       = angle + next velocity * dt
```

Every CSV row shows time, target angle, actual angle, angular velocity, applied torque, and a saturation flag. The last row records the terminal state with zero applied torque because there is no following update interval. The baseline, default, and low-torque experiments use identical setpoint times.

## Test

```bash
c++ -std=c++17 -Wall -Wextra -pedantic test_simulator.cpp simulator.cpp -o test_simulator
./test_simulator
```

Seven automated checks cover equilibrium, torque clamping, time/setpoint transitions, default tracking, disabled control, invalid configuration, and CSV data structure.

## Scope and limitations

This is a simplified rigid-joint numerical demonstration, not a medical robot controller. It omits gravity, joint limits, friction nonlinearities, actuator dynamics, delay, sensor noise, biomechanics, human contact, and real-time safety controls. Model parameters are arbitrary training examples, not hardware specifications or rehabilitation guidance. Do not connect this program to a device, robot, or patient.
