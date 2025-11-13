
# production_calculator.py
"""
Industrial Production Calculator
Author: Rihan Shahazad S F
Branch: Industrial Engineering, CET Trivandrum
"""

import sys
import csv
from pathlib import Path

def analyze(rows):
    total_planned = sum(float(r['planned_output']) for r in rows)
    total_actual = sum(float(r['actual_output']) for r in rows)
    total_downtime = sum(float(r.get('downtime_minutes', 0)) for r in rows)

    efficiency = (total_actual / total_planned * 100) if total_planned else 0
    downtime_percent = (total_downtime / (len(rows) * 8*60) * 100) if rows else 0

    print("\n=== Production Summary ===")
    print(f"Total planned output : {total_planned:.2f}")
    print(f"Total actual output  : {total_actual:.2f}")
    print(f"Overall Efficiency   : {efficiency:.2f}%")
    print(f"Total downtime (min) : {total_downtime:.1f}")
    print(f"Downtime percent (of total shift time): {downtime_percent:.2f}%")
    print("==========================")

def read_csv(path):
    with open(path, newline='') as f:
        reader = csv.DictReader(f)
        return list(reader)

def interactive():
    rows = []
    print("Enter shift data (leave name blank to finish):")
    while True:
        shift = input("\nShift name: ").strip()
        if not shift:
            break
        planned = input("Planned output: ").strip() or "0"
        actual = input("Actual output: ").strip() or "0"
        downtime = input("Downtime minutes: ").strip() or "0"
        rows.append({
            'shift': shift,
            'planned_output': planned,
            'actual_output': actual,
            'downtime_minutes': downtime
        })
    analyze(rows)

if __name__ == "__main__":
    if len(sys.argv) > 1:
        path = Path(sys.argv[1])
        if path.exists():
            data = read_csv(path)
            analyze(data)
        else:
            print(f"File {path} not found.")
    else:
        interactive()
