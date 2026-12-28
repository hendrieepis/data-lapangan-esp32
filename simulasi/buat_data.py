"""Data SIMULASI, bukan data lapangan. 14 hari v1.2, lalu 14 hari v1.3."""
import csv, random, sys
from datetime import datetime, timedelta
random.seed(13)
out = csv.writer(sys.stdout, lineterminator="\n")
out.writerow(["waktu", "alat", "versi", "kejadian", "nilai"])
for hari in range(28):
    d = datetime(2026, 11, 2) + timedelta(days=hari)
    versi = "v1.2" if hari < 14 else "v1.3"
    baris = []
    tekan = hari not in (4, 9, 12) if hari < 14 else hari == 20
    if tekan:
        awal = d + (timedelta(hours=5, minutes=random.randint(4, 17)) if hari < 14 else timedelta(hours=6, minutes=6))
        baris += [(awal, "tombol", 1), (d + (timedelta(hours=5, minutes=random.randint(44, 56)) if hari < 14 else timedelta(hours=6, minutes=31)), "tombol", 0)]
    if hari in (0, 14): baris.append((d + timedelta(hours=9), "hidup", 1 if hari == 0 else 3))
    baris.append((d + timedelta(hours=12), "cahaya", random.randint(2700, 2900) if hari < 8 else random.randint(1150, 1250) if hari < 11 else random.randint(2700, 2900)))
    for w, k, n in sorted(baris): out.writerow([w.strftime("%Y-%m-%d %H:%M"), "taman-01", versi, k, n])
