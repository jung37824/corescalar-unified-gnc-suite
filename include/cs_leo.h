/* include/cs_leo.h
 * CoreScalar LEO Real-Time Orbit Determination (RTOD) SDK - Public C99 ABI (v1.1.0)
 * Copyright (c) 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.
 *
 * Black-box public interface only. Pure C99 ABI | 0 B Heap | 64-byte aligned
 * static workspace | Strict IEEE-754 FP64 | Zero C++ runtime (libstdc++) dependency.
 */
#ifndef CS_LEO_H
#define CS_LEO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CS_LEO_ABI_MAJOR 1u
#define CS_LEO_ABI_MINOR 1u
#define CS_LEO_ABI_PATCH 0u
#define CS_LEO_ABI_VERSION \
    ((CS_LEO_ABI_MAJOR << 16) | (CS_LEO_ABI_MINOR << 8) | CS_LEO_ABI_PATCH)

#define CS_LEO_WORKSPACE_ALIGN 64u
#define CS_LEO_CORE_STATES     13u

#if defined(CS_LEO_BUILD_LITE)
  #define CS_LEO_MAX_SATS_DEFAULT   20u
  #define CS_LEO_MAX_GRAV_DEGREE    10u
  #define CS_LEO_SINGLE_FREQ_ONLY   1u
#else
  #define CS_LEO_MAX_SATS_DEFAULT   32u
  #define CS_LEO_MAX_GRAV_DEGREE    60u
  #define CS_LEO_SINGLE_FREQ_ONLY   0u
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(CS_LEO_BUILD_DLL)
    #define CS_LEO_API __declspec(dllexport)
  #elif defined(CS_LEO_USE_DLL)
    #define CS_LEO_API __declspec(dllimport)
  #else
    #define CS_LEO_API
  #endif
#elif defined(__GNUC__) || defined(__clang__)
  #if defined(CS_LEO_BUILD_SHARED)
    #define CS_LEO_API __attribute__((visibility("default")))
  #else
    #define CS_LEO_API
  #endif
#else
  #define CS_LEO_API
#endif

typedef enum cs_leo_status {
    CS_LEO_OK                   =  0,
    CS_LEO_ERR_NULL_PTR         = -1,
    CS_LEO_ERR_INVALID_ARG      = -2,
    CS_LEO_ERR_ALIGN            = -3,
    CS_LEO_ERR_WORKSPACE_SMALL  = -4,
    CS_LEO_ERR_NOT_INITIALIZED  = -5,
    CS_LEO_ERR_INSUFFICIENT_SAT = -6,
    CS_LEO_ERR_NUMERICAL        = -7,
    CS_LEO_ERR_GRAVITY_MODEL    = -8,
    CS_LEO_ERR_LICENSE_INVALID  = -100,
    CS_LEO_ERR_LICENSE_EXPIRED  = -101
} cs_leo_status_t;

typedef enum cs_leo_mode {
    CS_LEO_MODE_WLS_ONLY     = 0, /* Single-epoch kinematic positioning */
    CS_LEO_MODE_RTOD_IF      = 1, /* Dual-frequency ionosphere-free RTOD (Pro) */
    CS_LEO_MODE_RTOD_GRAPHIC = 2  /* Single-frequency GRAPHIC RTOD (Pro & Lite) */
} cs_leo_mode_t;

typedef enum cs_leo_ephem_grade {
    CS_LEO_EPHEM_BRDC    = 0, /* Broadcast ephemeris autonomous preset */
    CS_LEO_EPHEM_PRECISE = 1  /* Precise ephemeris / real-time SSR preset */
} cs_leo_ephem_grade_t;

typedef enum cs_leo_rel_mode {
    CS_LEO_REL_NATIVE        = 0, /* CoreScalar native scalar-vector mode */
    CS_LEO_REL_CALIBRATED_4D = 1  /* Standard geodetic reference mode */
} cs_leo_rel_mode_t;

typedef enum cs_leo_constellation {
    CS_LEO_SYS_GPS     = 0,
    CS_LEO_SYS_GALILEO = 1,
    CS_LEO_SYS_BEIDOU  = 2,
    CS_LEO_SYS_GLONASS = 3,
    CS_LEO_SYS_QZSS    = 4
} cs_leo_constellation_t;

typedef enum cs_leo_nav_status {
    CS_LEO_SOL_NONE       = 0,
    CS_LEO_SOL_WLS_INIT   = 1,
    CS_LEO_SOL_PROP_ONLY  = 2, /* Autonomous orbital & clock coasting during outage */
    CS_LEO_SOL_RTOD_FLOAT = 3  /* Real-time reduced-dynamic tracking */
} cs_leo_nav_status_t;

/* Configurable force-model feature bitmask */
#define CS_LEO_FORCE_GM_J2       (1u << 0)  /* Central gravity + oblateness */
#define CS_LEO_FORCE_GRAV_SH     (1u << 1)  /* Spherical harmonic gravity field (up to NxN) */
#define CS_LEO_FORCE_REL_1PN     (1u << 2)  /* Relativistic gravity model (primary) */
#define CS_LEO_FORCE_REL_LT      (1u << 3)  /* Relativistic rotational frame term */
#define CS_LEO_FORCE_REL_DS      (1u << 4)  /* Relativistic solar-system precession term */
#define CS_LEO_FORCE_DRAG        (1u << 5)  /* Upper-atmosphere aerodynamic drag */
#define CS_LEO_FORCE_SRP         (1u << 6)  /* Solar radiation pressure with eclipse model */
#define CS_LEO_FORCE_3B_SUN      (1u << 7)  /* Solar third-body gravity */
#define CS_LEO_FORCE_3B_MOON     (1u << 8)  /* Lunar third-body gravity */
#define CS_LEO_FORCE_EMPIRICAL   (1u << 9)  /* RTN empirical acceleration states */
#define CS_LEO_FORCE_SOLID_TIDES (1u << 10) /* Solid Earth tidal gravity perturbation */
#define CS_LEO_FORCE_ALL_PRO     (0x7FFu)
#define CS_LEO_FORCE_LITE_DEF    (CS_LEO_FORCE_GM_J2 | CS_LEO_FORCE_REL_1PN | \
                                  CS_LEO_FORCE_DRAG  | CS_LEO_FORCE_EMPIRICAL)

/* Configurable observation & filter feature bitmask */
#define CS_LEO_FEAT_SHAPIRO      (1u << 0) /* Gravitational signal propagation delay */
#define CS_LEO_FEAT_TX_J2_CLK    (1u << 1) /* Transmitter periodic relativistic clock term */
#define CS_LEO_FEAT_LEO_REL_CLK  (1u << 2) /* Deterministic on-board relativistic clock model */
#define CS_LEO_FEAT_ANT_PCO      (1u << 3) /* Attitude-driven antenna phase center offset */
#define CS_LEO_FEAT_IGG3         (1u << 4) /* Adaptive robust outlier gating */
#define CS_LEO_FEAT_TOPK_SEL     (1u << 5) /* Elevation/CN0 Top-K channel selector */
#define CS_LEO_FEAT_PHASE_WINDUP (1u << 6) /* Carrier phase wind-up compensation */
#define CS_LEO_FEAT_DEFAULT      (0x7Fu)

/* Per-satellite observation validity flags */
#define CS_LEO_OBS_P1           (1u << 0)
#define CS_LEO_OBS_P2           (1u << 1)
#define CS_LEO_OBS_L1           (1u << 2)
#define CS_LEO_OBS_L2           (1u << 3)
#define CS_LEO_OBS_DOPPLER1     (1u << 4)
#define CS_LEO_OBS_SLIP_HINT    (1u << 5)
#define CS_LEO_OBS_POS_AT_TTX   (1u << 6) /* 1: sat_pos_ecef already evaluated at transmit epoch */

/* Read-only gravity spherical harmonic coefficient table (ROM / Flash) */
typedef struct cs_leo_gravity_model {
    uint32_t max_degree;
    uint32_t max_order;
    double gm_m3_s2;
    double ref_radius_m;
    const double *c_nm;
    const double *s_nm;
} cs_leo_gravity_model_t;

typedef struct cs_leo_ctx cs_leo_ctx_t;

/* Optional serialized evaluation / production license token */
typedef struct cs_leo_license_blob {
    const uint8_t *data;
    size_t size;
    uint64_t device_id;
} cs_leo_license_blob_t;

typedef struct cs_leo_config {
    uint32_t abi_version;
    cs_leo_mode_t mode;
    cs_leo_ephem_grade_t ephem_grade;
    cs_leo_rel_mode_t rel_mode;

    uint32_t max_sats;
    uint32_t force_mask;
    uint32_t feature_flags;
    uint32_t grav_degree;
    uint32_t grav_order;
    uint32_t reserved0;

    const cs_leo_gravity_model_t *gravity_model;

    double mass_kg;
    double area_drag_m2;
    double area_srp_m2;
    double cd_init;
    double cr_init;
    double ant_pco_body_m[3];

    double rk4_max_step_s;
    double emp_tau_rtn_s[3];
    double emp_sigma_rtn[3];

    double osc_sf;
    double osc_sg;
    double sigma_code_m;
    double sigma_phase_m;
    double elev_mask_rad;
    double igg3_k0;
    double igg3_k1;
} cs_leo_config_t;

typedef struct cs_leo_sat_obs {
    uint8_t sys;
    uint8_t prn;
    uint16_t valid_mask;
    uint32_t reserved;

    double f1_hz;
    double f2_hz;

    double sat_pos_ecef[3];
    double sat_vel_ecef[3];
    double sat_clk_bias_s;
    double sat_clk_drift_sps;

    double p1_m;
    double p2_m;
    double l1_cycles;
    double l2_cycles;
    double doppler1_hz;
    double cn0_dbhz;
} cs_leo_sat_obs_t;

typedef struct cs_leo_epoch_input {
    uint32_t gps_week;
    uint32_t num_sats;
    double gps_tow_s;

    uint32_t eop_valid;
    uint32_t att_valid;
    double tai_minus_utc_s;
    double ut1_minus_utc_s;
    double xp_rad;
    double yp_rad;

    double att_q_b2eci[4]; /* Scalar-first spacecraft body-to-ECI quaternion */

    double f107_flux;
    uint32_t maneuver_flag;
    uint32_t reserved;

    const cs_leo_sat_obs_t *sats;
} cs_leo_epoch_input_t;

typedef struct cs_leo_solution {
    uint32_t gps_week;
    cs_leo_nav_status_t status;
    double gps_tow_s;

    uint32_t sats_used;
    uint32_t sats_rejected_igg3;
    uint32_t cycle_slip_count;
    uint32_t prop_only_active;

    double pos_eci[3];
    double vel_eci[3];
    double pos_ecef[3];
    double vel_ecef[3];
    double std_rtn[3];

    double clk_bias_m;
    double clk_drift_mps;
    double cd_est;
    double cr_est;
    double a_emp_rtn[3];

    double pdop;
    double rms_code_m;
    double rms_phase_m;
    double outage_duration_s;
} cs_leo_solution_t;

typedef struct cs_leo_diagnostics {
    size_t workspace_bytes_used;
    uint64_t total_epochs;
    uint64_t heap_alloc_bytes;
    double last_leo_rel_clk_m;
    double last_a_rel_1pn_mps2;
    double last_shapiro_max_mm;
    double last_sagnac_guard_err_m;
} cs_leo_diagnostics_t;

/* =========================================================================
 * 7 Exported Public C99 ABI Symbols
 * ========================================================================= */
CS_LEO_API uint32_t cs_leo_get_abi_version(void);

CS_LEO_API cs_leo_status_t cs_leo_default_config(
    cs_leo_mode_t mode,
    cs_leo_ephem_grade_t ephem_grade,
    cs_leo_config_t *out_cfg
);

CS_LEO_API size_t cs_leo_workspace_size(
    const cs_leo_config_t *cfg
);

CS_LEO_API cs_leo_status_t cs_leo_init(
    void *workspace_mem,
    size_t workspace_bytes,
    const cs_leo_config_t *cfg,
    const cs_leo_license_blob_t *license_opt,
    cs_leo_ctx_t **out_ctx
);

CS_LEO_API cs_leo_status_t cs_leo_reset(
    cs_leo_ctx_t *ctx
);

CS_LEO_API cs_leo_status_t cs_leo_step_epoch(
    cs_leo_ctx_t *ctx,
    const cs_leo_epoch_input_t *input,
    cs_leo_solution_t *out_sol
);

CS_LEO_API cs_leo_status_t cs_leo_get_diagnostics(
    const cs_leo_ctx_t *ctx,
    cs_leo_diagnostics_t *out_diag
);

#ifdef __cplusplus
}
#endif

#endif /* CS_LEO_H */
