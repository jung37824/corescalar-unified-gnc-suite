# Security, IP Protection & Enterprise Evaluation Policy

CoreScalar Inc. operates a strict source-free binary distribution and IP protection policy across all CoreScalar engines prior to and during international patent prosecution.

## 1. Public Repository Scope vs. Evaluation SDK Scope

| Asset | Public GitHub Repository | Serialized Evaluation SDK (On Request) | Commercial Production License |
| :--- | :---: | :---: | :---: |
| Benchmark JSONs, Charts & Reports | Included | Included | Included |
| Public Black-Box C99 ABI Headers (`cs_leo.h`, `cs_oisl.h`) | Included | Included | Included |
| C99 Integration Templates & CMake | Included | Included | Included |
| Compiled Native Libraries (`libcs_leo_pro`, `libcs_leo_lite`, `libcs_oisl`) | Not Included | **Included (Evaluation Build)** | **Included (Unlimited Build)** |
| C99 Source Code / Mathematical Internals | Never Disclosed | Never Disclosed | Source Escrow Optional (Enterprise) |

## 2. Evaluation Binary Hardening & Distribution Controls

All evaluation SDK deliveries follow CoreScalar's standard enterprise security workflow:

1. **Symbol & Runtime Hardening:** Compiled as stripped Pure C99 libraries with `-fvisibility=hidden` exposing strictly `7` (`cs_leo_*`) or `5` (`cs_oisl_*`) ABI symbols, zero debug metadata, and zero `libstdc++` / `libgcc_s` dependencies.
2. **Dual-Limit Trial Enforcement:** Evaluation builds enforce configurable time-window expiration (default `30–90 days`) and per-session epoch quotas, while maintaining bit-exact numerical parity with commercial production builds.
3. **Per-Client Serial Watermarking & Audit Ledger:** Every issued evaluation package carries a unique client-bound serial identifier logged in CoreScalar's distribution registry.
4. **Encrypted Delivery:** Packages are distributed as **AES-256 encrypted `.7z` archives** with detached `.sha256` integrity manifests; archive passwords are transmitted out-of-band via a separate channel.

## 3. Supported Target Platforms (Evaluation & Production)

* **Linux:** `x86_64`, `ARM64 (aarch64)` (GCC / Clang, glibc & musl)
* **Embedded / Flight RTOS (On Request):** ARM Cortex-R5/R52, Cortex-M4/M7/M33 (FPU FP64), LEON3/LEON4/NOEL-V (SPARC / RISC-V), FreeRTOS, RTEMS, VxWorks (static `.a` archive, 0 B Heap, `< 4 KB` stack)

## 4. Requesting an Evaluation Package

To request a serialized evaluation SDK, contact **`k.jung@corescalar.com`** with:
1. Organization name and engineering contact
2. Target platform / compiler toolchain (e.g., Linux x86_64, ARM64, Cortex-R5, RTEMS)
3. Desired edition (`LEO-Pro`, `LEO-Lite < 64 KB`, `OISL`, or Full Suite)
