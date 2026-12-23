import csv
import time

import serial  # type: ignore

ser = serial.Serial('COM3', 115200, timeout=1)
time.sleep(8)
filename = input("Name this Trial: ")
rows = 0
ser.write(b"s")

with open(f"{filename}.csv", "w", newline='') as f:
    writer = csv.writer(f)
    writer.writerow(["time_ms", "throttle_us", "grams",])
    try:
        while True:
            line = ser.readline().decode(errors="ignore").strip()
            print(line)
            if not line:
             continue
            if "illed" in line or "Finished" in line:
                break
            parts = line.split(",")
            if len(parts) == 3:
                try:
                  nums = [float(x) for x in parts]
                  writer.writerow(nums)
                  rows += 1
                except ValueError:
                   continue
    except KeyboardInterrupt:
       ser.write(b"k")
       print("\nKilled")
ser.close()
print(f"Saved {rows} rows to {filename}.csv")
       
               





