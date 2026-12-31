# Biomedical Bench Signal Analyzer

[Read the one-page project report](02_Signal_Analyzer_Report.pdf).

This command-line program reads synthetic voltage samples from CSV and summarizes the signal using basic electrical measurement statistics.

## Build and run

```bash
c++ -std=c++17 -Wall -Wextra -pedantic signal_analyzer.cpp -o signal_analyzer
./signal_analyzer samples.csv
```

Expected: 8 samples, mean 0 mV, RMS 1.414 mV, minimum -2 mV, maximum 2 mV, peak-to-peak 4 mV.

## Input format

CSV requires the header `time_s,voltage_mv`, one pair of numeric fields per row, and strictly increasing nonnegative times. The included file contains two cycles of a fictional ±2 mV waveform. No quoted fields or missing samples are supported. Supply another synthetic file as the argument to analyze it.

The mean is the sum divided by sample count, RMS is the square root of the mean squared voltage, and peak-to-peak is maximum minus minimum. The results are unweighted sample statistics, not time-weighted statistics for irregular sampling.

## Test

```bash
c++ -std=c++17 -Wall -Wextra -pedantic test_signal.cpp -o test_signal
./test_signal
```

Five automated checks cover known signals, one-sample behavior, and invalid timestamps, nonfinite values, and malformed input.

## Scope and limitations

Demonstrates file parsing, loops, vectors, input validation, and signal statistics. It does not diagnose a condition, detect ECG events, qualify signal quality, measure medical-device safety, or process actual patient data. No frequency analysis or filtering is implemented.
