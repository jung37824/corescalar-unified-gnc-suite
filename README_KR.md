# CoreScalar Unified GNC Suite (v1.1.1)

동결된 3개 CoreScalar C99 비행 엔진—**LEO RTOD v1.1.0** (`0x00010100`), **OISL v1.0.0** (`0x00010000`), **ADCS v1.1.0** (`0x00010100`)—의 개별 단독 성능과, 헤더 전용 브리지(`cs_adcs_gnc_bridge.h`)로 결합한 **통합 GNC Suite v1.1.1** 검증 결과를 함께 제공하는 단일 공개 저장소입니다. 모든 평가는 **코어 수정 0바이트 (`27/27 SHA-256 MATCH`) 및 동적 힙 할당 0회** 조건에서 수행되었습니다.

## 1. 엔진 라인업 및 자원 요약

| 구성 요소 | ABI 버전 | 정적 SRAM (Pro / Lite) | 최대 스택 | 평상시 실행 시간 (평균 / P99) | 동적 힙 |
| :--- | :---: | :---: | :---: | :---: | :---: |
| LEO RTOD v1.1.0 (`libcs_leo`) | `0x00010100` | 139,712 B (136.44 KB) / 48,256 B (47.12 KB) | N/A | 1,278.2 / 1,464.2 us (Pro 24h) | 0 |
| OISL v1.0.0 (`libcs_oisl`) | `0x00010000` | 22,440 B (stripped, 5개 심볼) | N/A | 14.19 / 16.68 us (2-Way 4회 호출) | 0 |
| ADCS v1.1.0 (`libcs_adcs`) | `0x00010100` | 8,256 B / 4,608 B | 976 B (예산 1,024 B) | 2.785 / 5.605 us (`Real_A` 3궤도) | 0 |
| 통합 GNC Suite v1.1.1 (3엔진) | 통합 | 148,056 B (144.59 KB) / 52,952 B (51.71 KB) | 제한 내 | 10 Hz ADCS / 0.1 Hz RTOD 실시간 | 0 |

- **코어 무결성**: 공개 헤더 및 동결 코어 전체 `27/27 SHA-256 MATCH`.
- **힙 할당 감사**: `total_3engine_heap_calls == 0` (`-Wl,--wrap=malloc/calloc/realloc/free`).
- **검증 게이트**: Gate A (3개 날짜 Suite-4 Pro 회귀), Gate B (`MAG1B` 기준 및 센서 노이즈 정합), Gate C (대칭형 A/B 제거 실험) — **전원 PASS**.

## 2. 개별 엔진 단독 벤치마크

### 2.1 LEO RTOD v1.1.0 (`docs/leo_oisl/`)

동적 힙 할당 0회 C99 실시간 궤도결정 엔진으로, 이중주파수 무전리층 조합(`LEO-Pro`, `GGM05S` 60x60)과 초저용량 단일주파수 `GRAPHIC`(`LEO-Lite`, `GGM05S` 10x10) 모드를 지원합니다.

**24시간 연속 실비행 및 실시간 IGS-RTS 벤치마크 (`2023-06-30`, GRACE-FO C, 8,563 관측 / 8,640 명목 에폭)**

| 시나리오 | 3D RMS | R / T / N RMS | P95 3D | 수렴 시간 | 평균 / P99 지연 | 정적 SRAM |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| R1 Pro 60x60 IGS Final + ANTEX | 0.0513 m | 0.0291 / 0.0347 / 0.0241 m | 0.0864 m | 90.0 s | 1,278.2 / 1,464.2 us | 139,712 B |
| R2 Pro 60x60 CNES Live IGS-RTS | 0.0894 m | 0.0591 / 0.0583 / 0.0331 m | 0.1534 m | 40.0 s | 1,264.5 / 1,429.3 us | 139,712 B |
| R3 Pro 60x60 GPS BRDC 자율항법 | 0.8897 m | 0.4905 / 0.7178 / 0.1891 m | 1.723 m | 140.0 s | 357.4 / 414.9 us | 139,712 B |
| R4 Lite 10x10 CNES Live IGS-RTS | 0.8347 m | 0.5964 / 0.4445 / 0.3787 m | 1.4316 m | 2,980.0 s | 131.9 / 156.7 us | 48,256 B |
| R5 Lite 10x10 GPS BRDC 자율항법 | 2.2525 m | 1.32 / 1.3607 / 1.2165 m | 3.7891 m | 수렴 유지 | 76.8 / 93.8 us | 48,256 B |

참고: 오프라인 재생 시 단일 WCET 스파이크(`88,430.1 us` R1, `87,208.2 us` R2, `17,057.1 us` R3, `6,006.3 us` R4, `1,199.7 us` R5)는 GRACE-FO의 실제 780 s (13분) `GPS1B` 수신 공백 직후 78개 10 s 구간을 한 번에 일괄 적분할 때만 발생합니다. 고정 주기 RTOS 구동 시 단일 틱 실행 시간은 평상시 P99(`<= 1.46 ms` Pro / `<= 0.16 ms` Lite) 이내로 제한됩니다.

**6시간 마스터 사양 (`2023-06-30`, 00:00-06:00 GPST, 2,161 에폭)**

| 프로파일 | 3D RMS | R / T / N RMS | P95 3D | 수렴 시간 | 평균 / WCET |
| :--- | :---: | :---: | :---: | :---: | :---: |
| LEO-Pro 정밀 + ANTEX (60x60) | 0.0499 m | 0.0252 / 0.038 / 0.0202 m | 0.093 m | 90.0 s | 1,265.5 / 1,600.4 us |
| LEO-Pro BRDC 자율항법 (60x60) | 0.8673 m | 0.5142 / 0.6629 / 0.2201 m | 1.7326 m | 140.0 s | 363.8 / 535.5 us |
| LEO-Pro BRDC 저지연 (40x40) | 0.9392 m | 0.5281 / 0.6976 / 0.3413 m | 1.8841 m | 140.0 s | 240.9 / 319.8 us |
| LEO-Lite 정밀 + ANTEX (10x10) | 0.6712 m | 0.5344 / 0.3849 / 0.1293 m | 1.2555 m | 2,440.0 s | 125.7 / 183.0 us |
| LEO-Lite BRDC 자율항법 (10x10) | 1.7718 m | 0.9655 / 1.0612 / 1.0397 m | 3.0476 m | 수렴 유지 | 71.5 / 134.7 us |

**물리·좌표계 단계별 개선(S1-S7, 6시간 GRACE-FO C)**
- **3D RMS 누적 개선**: `0.3946 m` (S1 초기 기준 40x40) -> `0.3751 m` (S2 고체지구조석) -> `0.3738 m` (S3 위상 와인드업) -> `0.2104 m` (S4 60x60) -> `0.075 m` (S5 IGS20 TX PCO 정렬) -> `0.061 m` (S6 IGS20 TX Nadir PCV) -> `0.0499 m` (S7 최종 60x60) — **`-87.35%`**.
- **반경방향 편향 개선**: `14.89 cm` (S4) -> `-0.54 cm` (S7).

**합성 전궤도 및 결함 허용 스트레스 검증 (`500 km LEO`, 95분, 회귀 테스트 7/7 PASS)**
- **300 s GNSS 단절 시 시계 관성 유지**: `0.02 m` (ON) vs `0.71 m` (OFF) — `35.5x` (합성 전궤도) / `6.3x` (타원 `e=0.04`) 개선.
- **결함 주입(50 m 코드 이상치 + 15사이클 슬립)**: 결함 후 3D RMS `0.016 m` (Pro) / `0.349 m` (Lite).
- **5 m/s 궤도 기동 회복**: 회복 시간 `5.0 s`, 기동 후 3D RMS `0.0073 m`.

![LEO RTOD 종합 스코어카드](docs/leo_oisl/fig1_executive_scorecard.png)
![LEO RTOD 24시간 안정성 및 RTN](docs/leo_oisl/fig2_24h_stability_and_rtn.png)
![LEO RTOD 정밀도 개선 및 지연시간](docs/leo_oisl/fig4_precision_progression_and_latency.png)

### 2.2 OISL v1.0.0 (`docs/leo_oisl/`)

광학 위성간 링크(OISL) 거리·거리율 및 양방향 위성군 시각동기화 모듈(`libcs_oisl.so`, stripped 바이너리 `22,440 B`, 공개 C99 심볼 `5`개, 힙 호출 `0`회).

**6시간 GRACE-FO `LRI1B` 실비행 및 시각동기 감사 (`2023-06-30`, 10,801 에폭 @ 0.5 Hz, `1064.5 nm` / `281.63 THz`)**

| 지표 | 측정치 | 비고 |
| :--- | :---: | :--- |
| 위성간 기선 거리 (평균 / 최소 / 최대) | 170.9294 / 170.6194 / 171.2835 km | GRACE-FO C/D |
| 지구 샤피로 지연 (평균 / 최소 / 최대) | 0.2208 / 0.22 / 0.2216 mm | 양방향 링크 |
| 지향 보정각 PAA (평균 / 최대) | 1.2647 / 1.2707 urad | 광학 지향각 |
| 2-Way 거리율 잔차 (ON) | RMS 4.2889 / P95 7.9801 / Max 16.0251 um/s | vs `LRI1B` |
| 1-Way 거리율 잔차 (ON vs OFF) | 4.2753 vs 7.5592 um/s (`-43.44%`) | P95 7.8962 vs 14.8525 um/s |
| CPU 실행 시간 (2-Way, 4회 호출) | 평균 14.19 / P95 16.68 / 최대 36.92 us | 힙 호출 `0`회 |
| 결정론적 동기 오차 (25 ms / 50 ms) | 0.0 ps / 0.0 um 잔차 | naive 181.3 / 253.7 ns 대비 |
| 몬테카를로 동기 (1,000회, 1 ps / 1 cm) | 0.691 ps RMS / 0.2188 mm 2-Way 거리 RMS | 호출당 평균 1.632 us |

![OISL LRI1B 검증 차트](docs/leo_oisl/fig3_oisl_lri1b_validation.png)

### 2.3 ADCS v1.1.0 (`docs/adcs/`)

외란 관측기 포함 6D/9D MEKF 및 저속 별추적기 자이로 FDIR을 탑재한 임베디드 자세결정제어 엔진(`libcs_adcs`, 정적 SRAM Pro `8,256 B` / Lite `4,608 B`, 함수당 최대 스택 `976 B`, 예산 `1,024 B`, 힙 호출 `0`회).

**실측 GFZ ISDC GRACE-FO L1B 비행 재생 및 SIL 검증 (`2023-06-30`)**

| 캠페인 | 프로파일 | 전체 RMS | 홀드아웃 / 9D 전환 후 RMS | Gyroless 전환 | 평균 / P99 WCET | 센서 거부 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| `Real_A_3orb_10s_holdout` | ADCS-Pro | 1.2566 arcsec | 1.2736 arcsec (ST 1.0913") | N/A | 2.785 / 5.605 us | 0 |
| `Real_A_24h_10s_holdout` | ADCS-Pro | 2.2446 arcsec | 2.2554 arcsec (ST 2.1448") | N/A | 2.775 / 5.522 us | 12 |
| `Real_A_3orb_1Hz_ref` | ADCS-Pro | 0.6636 arcsec | ST 관측 0.6636 arcsec | N/A | 3.868 / 6.062 us | 0 |
| `Real_B_fault_9D_3orb_1Hz_ref` | ADCS-Pro | 0.4045 arcsec | 9D 0.2912 arcsec | 2.0 s | 4.684 / 8.391 us | 0 |
| `Real_B_fault_9D_3orb_5s_holdout` | ADCS-Pro | 2.0992 arcsec | 9D 0.6391 arcsec | 10.0 s | 3.487 / 7.932 us | 0 |
| `Real_B_fault_9D_3orb_5s_offtick` | ADCS-Pro | 5,444.95 arcsec | 9D 0.6394 arcsec (P95 1.5198") | 14.0 s | 3.461 / 7.893 us | 16 |
| `Real_C2_Lite_IMU_MAG_synth_CSS` | ADCS-Lite | 3,636.487 arcsec | 3,636.487 arcsec | N/A | 1.817 / 2.755 us | 14 |
| 합성 SIL 정상 (3궤도) | ADCS-Pro | 3.4718 arcsec | 0.000964 deg (DOB 0.000126 N*m) | N/A | 7.973 / 16.291 us | 247 |
| 합성 SIL Gyroless (3궤도) | ADCS-Pro | 8.5976 arcsec | 9D 9.9847 arcsec | 2.0 s | 10.164 / 20.639 us | 190 |
| 합성 SIL 정상 (3궤도) | ADCS-Lite | 368.0236 arcsec | 0.102229 deg | N/A | 3.851 / 11.378 us | 0 |

- **v1.1.0 저속 ST 자이로 FDIR 보완**: 저속 별추적기 갱신(5 s / 10 s 주기) 환경에서 on-tick 및 off-tick 자이로 결함을 모두 탐지하고 9D Gyroless 모드로 자세를 재정렬(`0.6391"` on-tick / `0.6394"` off-tick 9D 전환 후 RMS).
- **자동 회귀 게이트**: SIL Phase-3 `12/12 PASS (Pro & Lite)`, 코어 단위 회귀 `8/8 PASS (Pro & Lite)`, SIL 지향 RMS `3.78 arcsec`.
- **비행 센서 사전 감사**: `SCA1B` vs Pines-IGRF-14/`MAG1B` 평균 `1.1188 deg`, `MAG1B` 노름 상대 오차 평균 `0.569%` (중앙값 `0.4%`, P95 `1.621%`), 편대 거리 평균 `170.947 km`.

![ADCS 실측 GRACE-FO 비행 재생](docs/adcs/fig1_real_gracefo_adcs_flight.png)
![ADCS 실측 GRACE-FO WCET 및 SRAM](docs/adcs/fig2_real_gracefo_wcet_sram.png)

## 3. 통합 GNC Suite v1.1.1 — 3개 우주환경 실비행 교차 검증 (`docs/suite/`)

| 지표 | 2023-06-30 평온 (Ap=6) | 2024-05-11 G5 폭풍 (Ap=271) | 2020-09-17 KBR 슬루 (Ap=2) |
| :--- | :---: | :---: | :---: |
| Suite-1A Pro Sat C 3D RMS | 0.0513 m | 0.0547 m | 0.0621 m |
| Suite-1A Pro Sat D 3D RMS | 0.0550 m | 0.0585 m | 0.0688 m |
| Suite-1B 연동 C 차이 (vs 1A) | -0.0012 mm | +0.0000 mm | +0.0000 mm |
| Suite-1B 연동 D 차이 (vs 1A) | +0.0012 mm | +0.0000 mm | +0.0000 mm |
| Suite-3 후단 RTOD C 차이 | -0.004 mm | +0.0000 mm | +0.0000 mm |
| Suite-1A 자세 제거 비교 (C) | N/A | N/A | 0.5232 m (8.4배 열화) |
| KBR 슬루 구간 (n=658, ECEF RTN) | N/A | N/A | 자세제거 53.37 / 1A 46.75 / 1B 46.74 mm |
| Suite-2 CNES RTS Sat C / D | 0.0894 / 0.0887 m | 0.1031 / 0.1014 m | 0.0823 / 0.0844 m |
| Suite-5 Lite GRAPHIC Sat C / D | 0.8347 / 1.1961 m | 0.8695 / 0.8279 m | 0.6008 / 0.5245 m |
| MAG1B vs IGRF-14 평균 (C / D) | N/A | 1.34 / 2.08 deg | 1.13 / 1.87 deg |
| ADCS-Pro 24h RMS Sat C / D | 2.8815 / 8.03 arcsec | 1.8647 / 2.5266 arcsec | 16.5399 / 2.2523 arcsec |
| ADCS-Pro 슬루 구간 전용 RMS | N/A | N/A | 38.726 arcsec (6,601 epochs) |
| ADCS-Pro 센서 거부 (C / D) | N/A | 0 / 3 (총 86,399) | 972 / 0 (총 86,399) |
| ADCS-Lite 3-orb RMS Sat C / D | 0.9371 / 2.0995 deg | 1.3463 / 2.4354 deg | 1.2321 / 2.0376 deg |
| Suite-3 FDIR 9D Gyroless RMS | 2.5967 arcsec (전체 2.9838", rej=0) | 5.1606 arcsec (rej=0) | 6.3843 arcsec (슬루 전, rej=0) |
| Suite-4 Co-Sim 지향 / 추정 | 4.000 / 2.559 arcsec | 4.249 / 2.560 arcsec | 4.207 / 2.542 arcsec |
| Suite-4 식 토크 스파이크 / 재잠금 | 0.00275 N*m / 0.10 s | 0.00363 N*m / 0.10 s | 0.00369 N*m / 0.10 s |
| Suite-4 RTOD 0.5s 레버암 RMS | 0.00575 mm | 0.00577 mm | 0.00576 mm |
| OISL LRI1B_Y 2W ON / 1W ON vs OFF | 4.66 / 4.67 vs 8.90 um/s | LRI 오프라인 (0건) | 3.72 / 3.73 vs 4.22 um/s |

※ 2020-09-17 No-Att 기준선 구분: 24시간 No-Att(0.523 m, 기동 창 0.529 m)는 안테나 PCO와 자세 보정을 모두 비활성화(att_valid = 0)한 조건이며, 기동 창 3자 비교(53.37 mm → 46.74 mm)는 명목 천저 PCO는 유지하되 3.83° 실기동 자세 편차만 미반영한 조건 대비 실측(SCA1B)·직결(ADCS-Pro) 자세 보정 효과를 분리 측정한 수치입니다.

### 시험 환경 및 한계 투명 공개
- **OISL 도플러 포착 여유**: `1064.5 nm` 파장 기준 `2023-06-30` 사후 `GNI1B` 2-Way ON RMS는 `4.6646 um/s`, 실시간 LEO RTOD 연동 시 `3,178.98 um/s` (`2.99 kHz` 도플러 편이)입니다. `2020-09-17` 실측 `LRI1B_Y` (`qualflg == 00000000`) 기준 `GNI1B` 2-Way ON RMS는 `3.7248 um/s`, `S1A Oracle` 연동 시 `1,410.57 um/s` (`1.33 kHz`)로 MHz급 광학 포착 대역폭 대비 충분한 여유가 있습니다.
- **공식 데이터셋 주석**: `2024-05-11` 기본 `cnt23136.sp3.gz` HTTP 404로 공식 백업본(`cnt23136_backup`, `cnt23140_backup`)을 사용했으며, `LRI1B_Y`는 레코드 0건(오프라인)이었습니다. `2023-06-30` GFZ 아카이브에는 `VGN1B` 파일이 포함되지 않았으며, Lite ADCS 프로파일은 `0.5 deg` 시뮬레이션 CSS 태양벡터(0% SCA1B)를 사용했습니다.
- **슬루 중 FDIR 경계 (`2020-09-17`)**: 슬루 이전(`0..16,980 s`)은 `6.3843 arcsec` (`rej=0`)를 유지하며, 실기동 슬루 중(`18,000..34,980 s`)에는 `st_stride=5` (0.2 Hz ST) `619.71 arcsec` / Gyroless `735.96 arcsec` (`전환 10.00 s, rej=300`)에서 `st_stride=1` (1 Hz ST) 적용 시 `403.00 arcsec` / Gyroless `478.65 arcsec` (`전환 2.00 s, rej=465`)로 개선됩니다.
- **정적 SRAM vs 하네스 구분**: `144.59 KB` (Pro) / `51.71 KB` (Lite) 수치는 파일 입출력 하네스 버퍼를 제외한 3개 동결 비행 엔진 정적 아레나 합산치입니다.

![통합 GNC Suite 24시간 연동 결과](docs/suite/fig1_gnc_suite_24h_integrated.png)
![통합 GNC Suite Co-Sim SRAM 및 WCET](docs/suite/fig2_gnc_suite_cosim_sram_wcet.png)
![통합 GNC Suite 극한 지자기폭풍 및 슬루 검증](docs/suite/fig3_gnc_suite_extreme_storm_slew.png)

## 4. 단일 저장소 폴더 구조
- `include/` — 공개 블랙박스 C99 ABI 헤더 4종 (`cs_leo.h`, `cs_oisl.h`, `cs_adcs.h`, `cs_adcs_gnc_bridge.h`)
- `examples/` — 3엔진 통합 및 개별 퀵스타트 예제 (`gnc_suite_quickstart.c`, `quickstart_leo_c99.c`, `quickstart_oisl_c99.c`, `adcs_quickstart.c`, `CMakeLists.txt`)
- `docs/leo_oisl/` — LEO RTOD v1.1.0 및 OISL v1.0.0 단독 벤치마크 JSON (5개) 및 `fig1`–`fig4` PNG 차트
- `docs/adcs/` — ADCS v1.1.0 단독 벤치마크 JSON (2개) 및 실비행/SIL/WCET PNG 차트 (4개)
- `docs/suite/` — 통합 GNC Suite v1.1.1 JSON 리포트 (4개) 및 `fig1`–`fig3` PNG 차트
- `docs/BENCHMARK_METHODOLOGY.md`, `docs/SECURITY_AND_EVALUATION.md` — 검증 방법론 및 보안 평가 정책

## 5. 빠른 빌드 / 링크 안내
별도 서면 라이선스로 제공받은 CoreScalar 바이너리 라이브러리(`libcs_leo_pro`, `libcs_adcs_pro`, `libcs_oisl`)를 `./lib/` 경로에 배치한 뒤 `Makefile` 또는 `examples/CMakeLists.txt`로 공개 퀵스타트 예제를 빌드합니다.

```bash
make        # C99 (-std=c99 -O3 -fno-fast-math)로 build/gnc_suite_quickstart 빌드
make clean  # build/ 정리
```

본 공개 저장소에는 엔진 바이너리가 포함되지 않으며, 평가용 바이너리는 CoreScalar Inc.로 문의해 주십시오.

## 6. 법적 고지, 독점 권리 및 특허 안내
**Copyright © 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.**

본 저장소의 문서, 벤치마크 리포트, 차트 및 공개 인터페이스 헤더는 비상업적 기술 평가 및 연동 참조 목적으로만 제공됩니다. 대상 엔진의 원천 소스코드는 공개되지 않으며 별도 서면 계약에 따라 바이너리 형태로만 제공됩니다. 상업적 사용, 재배포, 수정, 2차 저작물 생성, 역설계(Reverse Engineering), 디컴파일, 디스어셈블 및 알고리즘 추출을 엄격히 금지합니다. 본 저장소에 소개된 기술 및 아키텍처는 **대한민국 특허 출원 중(Patent Pending)**입니다.
