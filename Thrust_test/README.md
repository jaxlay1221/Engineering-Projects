# Load Cell Thrust Test Stand

A low-cost static thrust stand for measuring brushless motor and propeller performance, built with an Arduino Uno, an HX711 load cell amplifier, and a Python data logger.

![Labeled thrust stand](Images/Thrust_Stand_Labeled.jpg)

## Key Result

| Setup | Peak thrust (mean ± SD, n = 3) |
|---|---|
| YoungRC A2212/13T 1000KV · 10×4.5 ABS prop · 3S LiPo | **822 ± 15 g** at 2000 µs |

This falls within the 700–885 g range sellers commonly list for A2212/1000KV motors with 10×4.5 props on 3S.

![Thrust vs throttle](Results/thrust_curve.png)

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
| Load cell | Bar-type strain gauge, 5 kg capacity_ |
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

1. **Calibrate the load cell** with known weights hung at the motor axis, divide the reading by the known weight to get the calibration number. It is recommended to do this with multiple items and take an average. Then set the factor in scale.set_scale()
2. **Calibrate the ESC** (prop off): send 2000 µs while battery is unplugged, connect the battery, wait for the beeps, then send 1000 µs.
3. **Upload** `Thrust_test.ino` to the Uno.
4. **Close the Arduino Serial Monitor**, then run:
   ```bash
   pip install pyserial
   python log_thrust.py (change COM3 to fit your port)
   ```
5. Enter a trial name following the 8 second delay to tare the scale, press Enter to start, and press **Ctrl+C at any time to kill the motor**.

## Safety

- Stand clamped to the table; motor overhangs the edge so the prop disc is clear of all surfaces
- Software kill switch (`k` command / Ctrl+C) plus the battery plug kept within reach as a physical cutoff
- ESC calibration and first spin-ups done with the **prop removed**
- Operator stands in a position with a barrier between them and the prop.
- Please wear eye protection

## What I Learned

- **ESC calibration** In the initial trials I noticed a flat line at the 1800 µs level at about 707 g of thrust. The ESC was hitting full power too early and following the recalibration the ESC continued a consistent step-up up trend until the max throttle at 2000 µs.
- **Averaging beats single samples.** In my first program I had written it in a way so that the serial monitor logged only the last reading of the load cell before it stepped up the throttle. Recognizing that this could be a cause of error I changed it so that it would average the last two seconds of reading at each phase. This change cut the run-to-run throttle spread to about 1% at low throttle.
- **Voltage effects on thrust.** I wanted to run the three trials back-to-back to see the effects that voltage drop had on the thrust readings. I had the hypothesis that thrust would decrease as voltage decreased, and this was backed by the readings of peak thrust in AVG1 > AVG2 > AVG3. This was to simulate how continuous use of a drone may affect its performance as time continues.

## Full Write-Up

See [`Docs/`](Docs/Thrust_Writeup.pdf) for the full report: method, calibration, results, and error analysis.

## Build Photos

<p>
  <img src="Images/Solder1.jpeg" width="32%">
  <img src="Images/Solder2.jpeg" width="32%">
  <img src="Images/Sensor.jpeg" width="32%">
</p>

---
*Built by Jaxon · Dec 2026*
