# CoreScalar Unified GNC Suite (v1.1.1)

Unified public verification repository presenting all three frozen CoreScalar C99 flight engines—**LEO RTOD v1.1.0** (`0x00010100`), **OISL v1.0.0** (`0x00010000`), and **ADCS v1.1.0** (`0x00010100`)—alongside the integrated **Unified GNC Suite v1.1.1** linked through the header-only bridge `cs_adcs_gnc_bridge.h`. All evaluations run with **zero dynamic heap allocation** and **zero core modifications** (`27/27 SHA-256 MATCH`).

## 1. Engine Portfolio & Resource Summary

| Component | ABI Version | Static SRAM (Pro / Lite) | Max Stack | Nominal Timing (Avg / P99) | Dynamic Heap |
| :--- | :---: | :---: | :---: | :---: | :---: |
| LEO RTOD v1.1.0 (`libcs_leo`) | `0x00010100` | 139,712 B (136.44 KB) / 48,256 B (47.12 KB) | N/A | 1,278.2 / 1,464.2 us (Pro 24h) | 0 |
| OISL v1.0.0 (`libcs_oisl`) | `0x00010000` | 22,440 B stripped binary (5 symbols) | N/A | 14.19 / 16.68 us (2-Way 4 calls) | 0 |
| ADCS v1.1.0 (`libcs_adcs`) | `0x00010100` | 8,256 B / 4,608 B | 976 B (budget 1,024 B) | 2.785 / 5.605 us (`Real_A` 3-orb) | 0 |
| Unified Suite v1.1.1 (3-engine) | Integrated | 148,056 B (144.59 KB) / 52,952 B (51.71 KB) | Bounded | Real-time 10 Hz ADCS / 0.1 Hz RTOD | 0 |

- **Core Immutability**: `27/27 SHA-256 MATCH` across all public headers and frozen engine cores.
- **Heap Audit**: `total_3engine_heap_calls == 0` (verified via `-Wl,--wrap=malloc/calloc/realloc/free`).
- **Validation Gates**: Gate A (Suite-4 Pro 3-date regression), Gate B (`MAG1B` reference & sensor noise consistency), and Gate C (symmetric A/B ablation) — **ALL PASS**.

## 2. Standalone Engine Benchmarks

### 2.1 LEO RTOD v1.1.0 (`docs/leo_oisl/`)

Real-time onboard orbit determination engine in C99 supporting dual-frequency ionosphere-free (`LEO-Pro`, `GGM05S` 60x60) and ultra-low-SRAM single-frequency `GRAPHIC` (`LEO-Lite`, `GGM05S` 10x10) modes with zero dynamic heap allocation.

**24-Hour Continuous Real-Flight & Live IGS-RTS Benchmark (`2023-06-30`, GRACE-FO C, 8,563 observed / 8,640 nominal epochs)**

| Scenario | 3D RMS | R / T / N RMS | P95 3D | Convergence | Avg / P99 Latency | Static SRAM |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| R1 Pro 60x60 IGS Final + ANTEX | 0.0513 m | 0.0291 / 0.0347 / 0.0241 m | 0.0864 m | 90.0 s | 1,278.2 / 1,464.2 us | 139,712 B |
| R2 Pro 60x60 CNES Live IGS-RTS | 0.0894 m | 0.0591 / 0.0583 / 0.0331 m | 0.1534 m | 40.0 s | 1,264.5 / 1,429.3 us | 139,712 B |
| R3 Pro 60x60 GPS BRDC Autonomous | 0.8897 m | 0.4905 / 0.7178 / 0.1891 m | 1.723 m | 140.0 s | 357.4 / 414.9 us | 139,712 B |
| R4 Lite 10x10 CNES Live IGS-RTS | 0.8347 m | 0.5964 / 0.4445 / 0.3787 m | 1.4316 m | 2,980.0 s | 131.9 / 156.7 us | 48,256 B |
| R5 Lite 10x10 GPS BRDC Autonomous | 2.2525 m | 1.32 / 1.3607 / 1.2165 m | 3.7891 m | Bounded | 76.8 / 93.8 us | 48,256 B |

Note: Single offline playback WCET spike (`88,430.1 us` R1, `87,208.2 us` R2, `17,057.1 us` R3, `6,006.3 us` R4, `1,199.7 us` R5) occurs only on the epoch resuming after GRACE-FO's real 780 s (13 min) `GPS1B` outage when batch-integrating 78x nominal 10 s intervals in one call. Under fixed-rate RTOS stepping, single-tick timing stays bounded by nominal P99 (`<= 1.46 ms` Pro / `<= 0.16 ms` Lite).

**6-Hour Master Specification (`2023-06-30`, 00:00-06:00 GPST, 2,161 epochs)**

| Profile | 3D RMS | R / T / N RMS | P95 3D | Convergence | Avg / WCET |
| :--- | :---: | :---: | :---: | :---: | :---: |
| LEO-Pro Precise + ANTEX (60x60) | 0.0499 m | 0.0252 / 0.038 / 0.0202 m | 0.093 m | 90.0 s | 1,265.5 / 1,600.4 us |
| LEO-Pro BRDC Autonomous (60x60) | 0.8673 m | 0.5142 / 0.6629 / 0.2201 m | 1.7326 m | 140.0 s | 363.8 / 535.5 us |
| LEO-Pro BRDC Low-Latency (40x40) | 0.9392 m | 0.5281 / 0.6976 / 0.3413 m | 1.8841 m | 140.0 s | 240.9 / 319.8 us |
| LEO-Lite Precise + ANTEX (10x10) | 0.6712 m | 0.5344 / 0.3849 / 0.1293 m | 1.2555 m | 2,440.0 s | 125.7 / 183.0 us |
| LEO-Lite BRDC Autonomous (10x10) | 1.7718 m | 0.9655 / 1.0612 / 1.0397 m | 3.0476 m | Bounded | 71.5 / 134.7 us |

**Physics & Reference Frame Ablation (S1-S7, 6h GRACE-FO C)**
- **Total 3D RMS Reduction**: `0.3946 m` (S1 initial baseline 40x40) -> `0.3751 m` (S2 + Solid Earth Tides) -> `0.3738 m` (S3 + Phase Wind-up) -> `0.2104 m` (S4 60x60) -> `0.075 m` (S5 + IGS20 TX PCO Alignment) -> `0.061 m` (S6 + IGS20 TX Nadir PCV) -> `0.0499 m` (S7 final 60x60 tuned) — **`-87.35%`**.
- **Radial Bias Reduction**: `14.89 cm` (S4) -> `-0.54 cm` (S7).

**Synthetic Full-Orbit & Fault-Tolerance Stress Audit (`500 km LEO`, 95 min, 7/7 regression suites PASS)**
- **300 s GNSS Outage Clock Coasting**: `0.02 m` drift (ON) vs `0.71 m` (OFF) — `35.5x` (synthetic full-orbit) / `6.3x` (elliptical `e=0.04`) improvement.
- **Fault Injection (50 m code outlier + 15-cyc slip)**: Post-fault 3D RMS `0.016 m` (Pro) / `0.349 m` (Lite).
- **Impulsive 5 m/s Orbit Maneuver**: Recovery time `5.0 s`, post-burn 3D RMS `0.0073 m`.

![LEO RTOD Executive Scorecard](docs/leo_oisl/fig1_executive_scorecard.png)
![LEO RTOD 24h Stability and RTN](docs/leo_oisl/fig2_24h_stability_and_rtn.png)
![LEO RTOD Precision Progression and Latency](docs/leo_oisl/fig4_precision_progression_and_latency.png)

### 2.2 OISL v1.0.0 (`docs/leo_oisl/`)

Optical inter-satellite link range/range-rate and two-way constellation time-synchronization module (`libcs_oisl.so`, `22,440 B` stripped binary, `5` exported C99 symbols, `0` heap calls).

**6-Hour GRACE-FO `LRI1B` Real-Flight & Sync Audit (`2023-06-30`, 10,801 epochs @ 0.5 Hz, `1064.5 nm` / `281.63 THz`)**

| Metric | Value | Notes |
| :--- | :---: | :--- |
| Baseline Range (mean / min / max) | 170.9294 / 170.6194 / 171.2835 km | GRACE-FO C/D |
| Earth Shapiro Delay (mean / min / max) | 0.2208 / 0.22 / 0.2216 mm | 2-Way link |
| Point-Ahead Angle (mean / max) | 1.2647 / 1.2707 urad | Optical link pointing |
| 2-Way Range-Rate Residual (ON) | RMS 4.2889 / P95 7.9801 / Max 16.0251 um/s | vs `LRI1B` |
| 1-Way Range-Rate Residual (ON vs OFF) | 4.2753 vs 7.5592 um/s (`-43.44%`) | P95 7.8962 vs 14.8525 um/s |
| CPU Timing (2-Way, 4 calls) | Avg 14.19 / P95 16.68 / Max 36.92 us | `0` heap calls |
| Deterministic Sync (25 ms / 50 ms) | 0.0 ps error / 0.0 um residual | vs naive 181.3 / 253.7 ns |
| Monte Carlo Sync (1,000 trials, 1 ps / 1 cm) | 0.691 ps RMS / 0.2188 mm 2-Way range RMS | 1.632 us avg per call |

![OISL LRI1B Validation](docs/leo_oisl/fig3_oisl_lri1b_validation.png)

### 2.3 ADCS v1.1.0 (`docs/adcs/`)

Embedded attitude determination and control engine (`libcs_adcs`) featuring a 6D/9D MEKF with disturbance observer, low-rate star-tracker gyro FDIR, `8,256 B` Pro / `4,608 B` Lite static SRAM, `976 B` max per-function stack (`1,024 B` budget), and `0` heap calls.

**Real GFZ ISDC GRACE-FO L1B Flight Replay & SIL Validation (`2023-06-30`)**

| Campaign | Profile | Overall RMS | Holdout / Post-9D RMS | Gyroless Switch | Avg / P99 WCET | Rejects |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `Real_A_3orb_10s_holdout` | ADCS-Pro | 1.2566 arcsec | 1.2736 arcsec (ST 1.0913") | N/A | 2.785 / 5.605 us | 0 |
| `Real_A_24h_10s_holdout` | ADCS-Pro | 2.2446 arcsec | 2.2554 arcsec (ST 2.1448") | N/A | 2.775 / 5.522 us | 12 |
| `Real_A_3orb_1Hz_ref` | ADCS-Pro | 0.6636 arcsec | ST obs 0.6636 arcsec | N/A | 3.868 / 6.062 us | 0 |
| `Real_B_fault_9D_3orb_1Hz_ref` | ADCS-Pro | 0.4045 arcsec | Post-9D 0.2912 arcsec | 2.0 s | 4.684 / 8.391 us | 0 |
| `Real_B_fault_9D_3orb_5s_holdout` | ADCS-Pro | 2.0992 arcsec | Post-9D 0.6391 arcsec | 10.0 s | 3.487 / 7.932 us | 0 |
| `Real_B_fault_9D_3orb_5s_offtick` | ADCS-Pro | 5,444.95 arcsec | Post-9D 0.6394 arcsec (P95 1.5198") | 14.0 s | 3.461 / 7.893 us | 16 |
| `Real_C2_Lite_IMU_MAG_synth_CSS` | ADCS-Lite | 3,636.487 arcsec | 3,636.487 arcsec | N/A | 1.817 / 2.755 us | 14 |
| Synthetic SIL Nominal (3 orb) | ADCS-Pro | 3.4718 arcsec | 0.000964 deg (DOB 0.000126 N*m) | N/A | 7.973 / 16.291 us | 247 |
| Synthetic SIL Gyroless (3 orb) | ADCS-Pro | 8.5976 arcsec | Post-9D 9.9847 arcsec | 2.0 s | 10.164 / 20.639 us | 190 |
| Synthetic SIL Nominal (3 orb) | ADCS-Lite | 368.0236 arcsec | 0.102229 deg | N/A | 3.851 / 11.378 us | 0 |

- **v1.1.0 Low-Rate ST Gyro FDIR Fix**: Detects sustained gyro faults across low-rate star tracker updates (5 s / 10 s stride) on both on-tick and off-tick fault injections and re-anchors attitude into 9D Gyroless mode (`0.6391"` on-tick / `0.6394"` off-tick post-9D RMS).
- **Automated Regression Gates**: SIL Phase-3 `12/12 PASS (Pro & Lite)`, Core Unit Regression `8/8 PASS (Pro & Lite)`, SIL pointing RMS `3.78 arcsec`.
- **Preflight Flight-Sensor Audit**: `SCA1B` vs Pines-IGRF-14/`MAG1B` mean `1.1188 deg`, `MAG1B` norm relative error `0.569%` mean (`0.4%` median, `1.621%` P95), formation range `170.947 km` mean.

![ADCS Real GRACE-FO Flight Replay](docs/adcs/fig1_real_gracefo_adcs_flight.png)
![ADCS Real GRACE-FO WCET and SRAM](docs/adcs/fig2_real_gracefo_wcet_sram.png)

## 3. Unified GNC Suite v1.1.1 — Three-Regime Cross-Validation (`docs/suite/`)

| Metric | 2023-06-30 Quiet (Ap=6) | 2024-05-11 G5 Storm (Ap=271) | 2020-09-17 KBR Slew (Ap=2) |
| :--- | :---: | :---: | :---: |
| Suite-1A Pro Sat C 3D RMS | 0.0513 m | 0.0547 m | 0.0621 m |
| Suite-1A Pro Sat D 3D RMS | 0.0550 m | 0.0585 m | 0.0688 m |
| Suite-1B Coupled C delta vs 1A | -0.0012 mm | +0.0000 mm | +0.0000 mm |
| Suite-1B Coupled D delta vs 1A | +0.0012 mm | +0.0000 mm | +0.0000 mm |
| Suite-3 Downstream RTOD C delta | -0.004 mm | +0.0000 mm | +0.0000 mm |
| Suite-1A No-Attitude Ablation (C) | N/A | N/A | 0.5232 m (8.4x worse) |
| KBR Slew Window (n=658, ECEF RTN) | N/A | N/A | No-Att 53.37 / 1A 46.75 / 1B 46.74 mm |
| Suite-2 CNES RTS Sat C / D | 0.0894 / 0.0887 m | 0.1031 / 0.1014 m | 0.0823 / 0.0844 m |
| Suite-5 Lite GRAPHIC Sat C / D | 0.8347 / 1.1961 m | 0.8695 / 0.8279 m | 0.6008 / 0.5245 m |
| MAG1B vs IGRF-14 Mean (C / D) | N/A | 1.34 / 2.08 deg | 1.13 / 1.87 deg |
| ADCS-Pro 24h RMS Sat C / D | 2.8815 / 8.03 arcsec | 1.8647 / 2.5266 arcsec | 16.5399 / 2.2523 arcsec |
| ADCS-Pro Maneuver Window Only | N/A | N/A | 38.726 arcsec (6,601 epochs) |
| ADCS-Pro Sensor Rejects (C / D) | N/A | 0 / 3 (of 86,399) | 972 / 0 (of 86,399) |
| ADCS-Lite 3-orb RMS Sat C / D | 0.9371 / 2.0995 deg | 1.3463 / 2.4354 deg | 1.2321 / 2.0376 deg |
| Suite-3 FDIR 9D Gyroless RMS | 2.5967 arcsec (overall 2.9838", rej=0) | 5.1606 arcsec (rej=0) | 6.3843 arcsec (pre-slew, rej=0) |
| Suite-4 Co-Sim Boresight / Att | 4.000 / 2.559 arcsec | 4.249 / 2.560 arcsec | 4.207 / 2.542 arcsec |
| Suite-4 Occ Torque Spike / Relock | 0.00275 N*m / 0.10 s | 0.00363 N*m / 0.10 s | 0.00369 N*m / 0.10 s |
| Suite-4 RTOD 0.5s Lever-Arm RMS | 0.00575 mm | 0.00577 mm | 0.00576 mm |
| OISL LRI1B_Y 2W ON / 1W ON vs OFF | 4.66 / 4.67 vs 8.90 um/s | LRI offline (0 records) | 3.72 / 3.73 vs 4.22 um/s |

Note on 2020-09-17 No-Attitude baselines: 24 h No-Att (0.523 m; maneuver windows 0.529 m) disables both antenna PCO and attitude rotation (att_valid = 0), whereas the 3-way maneuver-window comparison (53.37 mm -> 46.74 mm) retains nominal-nadir PCO and isolates the 3.83 deg dynamic maneuver attitude deviation corrected by SCA1B / coupled ADCS-Pro.

### Test Conditions & Transparent Limitations
- **OISL Doppler Margin**: Using `1064.5 nm` optical wavelength, `2023-06-30` post-processed `GNI1B` truth 2-Way ON RMS is `4.6646 um/s` while real-time LEO RTOD coupled range-rate RMS is `3,178.98 um/s` (`2.99 kHz` Doppler shift). On `2020-09-17`, primary `LRI1B_Y` (`qualflg == 00000000`) `GNI1B` truth 2-Way ON RMS is `3.7248 um/s`, while `S1A Oracle` coupled range-rate RMS is `1,410.57 um/s` (`1.33 kHz` Doppler shift)—both well within MHz-class optical acquisition bandwidths.
- **Data Availability Disclosures**: On `2024-05-11`, official backup products (`cnt23136_backup`, `cnt23140_backup`) were used because primary `cnt23136.sp3.gz` returned HTTP 404, and `LRI1B_Y` recorded 0 epochs (instrument offline). On `2023-06-30`, `VGN1B` files were absent from the GFZ archive, and the Lite ADCS profile uses a simulated `0.5 deg` CSS sun vector (0% SCA1B).
- **Mid-Slew FDIR Boundary (`2020-09-17`)**: Pre-slew Suite-3 FDIR (`0..16,980 s`) holds `6.3843 arcsec` (`rej=0`). During the active KBR calibration slew (`18,000..34,980 s`), `st_stride=5` (0.2 Hz ST) yields `619.71 arcsec` overall / `735.96 arcsec` gyroless (`switch=10.00 s, rejects=300`), while `st_stride=1` (1 Hz ST) improves to `403.00 arcsec` overall / `478.65 arcsec` gyroless (`switch=2.00 s, rejects=465`).
- **Static SRAM vs Host Harness**: Reported SRAM figures (`144.59 KB` Pro / `51.71 KB` Lite) reflect the 3 frozen flight-engine static arenas excluding test-harness file-I/O buffers.

![Unified GNC Suite 24h Integrated](docs/suite/fig1_gnc_suite_24h_integrated.png)
![Unified GNC Suite Co-Sim SRAM and WCET](docs/suite/fig2_gnc_suite_cosim_sram_wcet.png)
![Unified GNC Suite Extreme Storm and Slew](docs/suite/fig3_gnc_suite_extreme_storm_slew.png)

## 4. Repository Structure
- `include/` — Public black-box C99 ABI headers (`cs_leo.h`, `cs_oisl.h`, `cs_adcs.h`, `cs_adcs_gnc_bridge.h`)
- `examples/` — Quickstart integration harnesses (`gnc_suite_quickstart.c`, `quickstart_leo_c99.c`, `quickstart_oisl_c99.c`, `adcs_quickstart.c`, `CMakeLists.txt`)
- `docs/leo_oisl/` — Standalone LEO RTOD v1.1.0 & OISL v1.0.0 benchmark JSONs (5 files) and `fig1`–`fig4` PNGs
- `docs/adcs/` — Standalone ADCS v1.1.0 benchmark JSONs (2 files) and flight/SIL/WCET PNGs (4 files)
- `docs/suite/` — Unified GNC Suite v1.1.1 JSON reports (4 files) and `fig1`–`fig3` PNGs
- `docs/BENCHMARK_METHODOLOGY.md`, `docs/SECURITY_AND_EVALUATION.md` — Verification methodology and security evaluation policies

## 5. Quickstart Build / Link
Place licensed CoreScalar binary libraries (`libcs_leo_pro`, `libcs_adcs_pro`, `libcs_oisl`) under `./lib/` and compile the public quickstart harness with either `Makefile` or `examples/CMakeLists.txt`:

```bash
make        # builds build/gnc_suite_quickstart using C99 (-std=c99 -O3 -fno-fast-math)
make clean  # removes build/
```

Engine binaries are not distributed in this public repository; contact CoreScalar Inc. for evaluation binaries under written license.

## 6. Legal, Proprietary & Patent Notice
**Copyright © 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.**

This repository contains documentation, benchmark reports, charts, and public interface headers solely for non-commercial technical evaluation and interoperability reference. Engine source code is not publicly released and is provided strictly in binary form under a separate written license agreement. Commercial use, redistribution, modification, derivative works, reverse engineering, decompilation, disassembly, and algorithm extraction are strictly prohibited. The technologies and architectures described herein are **Patent Pending** (Republic of Korea).
