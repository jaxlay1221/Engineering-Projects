# Load Cell Thrust Test Stand

A low-cost static thrust stand for measuring brushless motor and propeller performance, built with an Arduino Uno, an HX711 load cell amplifier, and a Python data logger.

![Labeled thrust stand](images/Thrust_Stand_Labeled.jpg)

## Key Result

| Setup | Peak thrust (mean ± SD, n = 3) |
|---|---|
| YoungRC A2212/13T 1000KV · 10×4.5 ABS prop · 3S LiPo | **822 ± 15 g** at 2000 µs |

This falls within the 700–885 g range sellers commonly list for A2212/1000KV motors with 10×4.5 props on 3S.

![Thrust vs throttle](results/thrust_curve.png)

## How It Works

1. The motor sits on a cantilevered arm attached to a bar load cell. The prop blows air **upward**, so thrust pushes the arm **down** into the load cell.
2. The **HX711** (24-bit ADC) reads the load cell's strain gauges.
3. The **Arduino** steps the ESC throttle from 1100 to 2000 µs in 100 µs steps, holding each step for 4 s and averaging the last 2 s of readings.
4. A **Python script** (pySerial) starts the trial, logs each step to a CSV, and sends a kill command on Ctrl+C.

## Hardware

| Component | Spec |
|---|---|
| Motor | YoungRC A2212/13T, 1000 KV |
| Propeller | 10 × 4.5, ABS plastic |
| ESC | 30 A, throttle-calibrated to 1000–2000 µs |
| Battery | 3S LiPo, 11.1 V, 2200 mAh, 40C, XT60 |
| Load cell | Bar-type strain gauge, _[X] kg capacity_ |
| Amplifier | HX711, 24-bit, ~10 Hz |
| Controller | Arduino Uno |
| Frame | 2×6 lumber base, wooden motor arm, clamped to table overhang |

## Repository Contents

```
load-cell-thrust-stand/
├── arduino/Thrust_test/Thrust_test.ino   # throttle ramp, averaging, kill switch
├── python/log_thrust.py                  # serial logger → CSV
├── data/                                 # raw CSVs for every run
├── results/                              # Excel workbook + charts
├── images/                               # photos and labeled diagram
└── docs/                                 # full write-up (PDF)
```

## How to Run It

1. **Calibrate the load cell** with known weights hung at the motor axis, then set the factor in `scale.set_scale()`.
2. **Calibrate the ESC** (prop off): send 2000 µs, connect the battery, wait for the beeps, then send 1000 µs.
3. **Upload** `Thrust_test.ino` to the Uno.
4. **Close the Arduino Serial Monitor**, then run:
   ```bash
   pip install pyserial
   python log_thrust.py
   ```
5. Enter a trial name, press Enter to start, and press **Ctrl+C at any time to kill the motor**.

## Safety

- Stand clamped to the table; motor overhangs the edge so the prop disc is clear of all surfaces
- Software kill switch (`k` command / Ctrl+C) plus the battery plug kept within reach as a physical cutoff
- ESC calibration and first spin-ups done with the **prop removed**
- Operator stands behind the stand, out of the prop plane

## What I Learned

- **ESC calibration matters.** Early data plateaued at about 707 g from 1800 to 2000 µs because the ESC hit full power early. Recalibrating fixed it.
- **Averaging beats single samples.** Averaging the last 2 s of each step cut low-throttle run-to-run spread to about 1%.
- **Battery voltage drives thrust.** Back-to-back runs ranked AVG1 > AVG2 > AVG3 as the pack drained, which is why voltage is logged with each run.

## Limitations and Next Steps

- End-of-run zero drift up to ~4 g (< 0.5% of peak), likely from creep in the wooden arm and load cell
- Replace the wooden arm with aluminum to reduce flex and vibration
- Add a current/voltage sensor (e.g., INA226) to measure efficiency in g/W
- Add RPM sensing and compare different props

## Full Write-Up

See [`docs/`](docs/) for the full report: method, calibration, results, and error analysis.

---
*Built by Jaxon · Dec 2026*
