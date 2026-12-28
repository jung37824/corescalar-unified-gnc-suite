# Benchmark Methodology & Public Dataset Provenance

This document defines the exact public datasets, coordinate frames, reference truths, and audit protocols used to produce all benchmark figures and JSON records in `docs/benchmarks/`.

## 1. Public Flight Datasets (Zero Synthetic Noise in Real-Flight Tracks)

1. **Spacecraft Flight Observations & Reference Orbits (GFZ ISDC GRACE-FO Level-1B RL04):**
   * Mission / Date: **GRACE-FO C** (RTOD) and **GRACE-FO C/D** (OISL), `2023-06-30` (GPS Week `2268`, DOY `181`).
   * Archive URL: `https://isdc-data.gfz.de/grace-fo/Level-1B/JPL/INSTRUMENT/RL04/2023/`
   * Files: `GPS1B_2023-06-30_C_04.txt` (10 s GPS POD code/carrier), `SCA1B_2023-06-30_C_04.txt` (1 Hz star-tracker quaternions), `VGN1B_2018-05-22_C_04.txt` (official JPL antenna PCO), `GNV1B_2023-06-30_C/D_04.txt` (1 Hz ECEF precise reference orbit), `GNI1B_2023-06-30_C/D_04.txt` (1 Hz ECI cross-check), `LRI1B_2023-06-30_Y_04.txt` (0.5 Hz inter-satellite laser interferometry).
   * Real Data Outage: The 24-hour `GPS1B` file contains `8,563 / 8,640` epochs due to one genuine `780 s` (`13 min`) onboard receiver data gap (`17:16:50 – 17:29:50 GPST`). No synthetic interpolation was applied across this gap.
2. **Earth Gravity Field:** Official ICGEM `GGM05S.gfc` converted to read-only static tables (`60×60` Pro, `40×40` Low-Latency Pro, `10×10` Lite).
3. **GNSS Ephemerides & Clocks:**
   * **Precise Final:** ESA Multi-GNSS Final `ESA0MGNFIN_2023181/182` (`5-min SP3` + `30-s CLK`) paired with official `igs20.atx` transmitter PCO/PCV.
   * **Live Real-Time SSR Archive:** CNES Real-Time NAV Service (`http://www.ppp-wizard.net/products/REAL_TIME/`, `cnt22685/cnt22686` 5-min orbit + 5-s real-time SSR clock). Pre-validated against ESA Final across `73,282` samples (`0.0779 m` orbit 3D RMS, `1.2504 m` clock std, `1.2460 m` SISRE).
   * **Autonomous Broadcast:** NOAA CORS / IGS `brdc1810.23n` + `brdc1820.23n` (zero ground augmentation; single-frequency `TGD` applied only to `LEO-Lite`).
4. **Earth Orientation & Solar Flux:** CelesTrak `EOP-Last5Years.txt` (`xp = 0.180283"`, `yp = 0.509101"`, `UT1-UTC = -0.0366739 s`, `TAI-UTC = 37 s`) and `SW-Last5Years.txt` (`F10.7 = 163.9 sfu`).

## 2. Evaluation Metrics & Audit Guarantees

* **Causal Forward-Only Filtering:** Every reported RTOD trajectory is generated strictly sequentially epoch-by-epoch with zero backward smoothing or post-processing.
* **Orbit Error Frame:** Engine ECEF/ECI position outputs are aligned epoch-by-epoch against JPL `GNV1B` spacecraft Center-of-Mass (CoM) truth and projected into Radial (`R`), Along-Track (`T`), and Cross-Track (`N`) components.
* **Steady-State Windows:** Reported for `t >= 900 s` (15 min) across all 24-hour and 6-hour Pro/BRDC runs, with `t >= 2,400 s` also archived in JSON for single-frequency Lite profiles. Quarterly `Q1–Q4` (6-hour blocks) verify absence of secular drift.
* **Zero-Heap Link-Time Audit:** Every CLI benchmark binary is linked with `-Wl,--wrap=malloc -Wl,--wrap=calloc -Wl,--wrap=realloc` wrapping all calls into `cs_leo_*` and `cs_oisl_*`. Any non-zero allocation aborts the benchmark with a failure exit code.
* **Latency & Memory Measurement:** Per-epoch latency is measured around `cs_leo_step_epoch()` using `CLOCK_MONOTONIC`; process peak resident memory is audited via Linux `/proc/self/status` (`VmHWM`).
