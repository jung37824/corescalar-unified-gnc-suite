/* include/cs_oisl.h
 * CoreScalar Optical Inter-Satellite Link (OISL) Module - Public C99 ABI (v1.0.0)
 * Copyright (c) 2026 CoreScalar Inc. All Rights Reserved. Patent Pending.
 *
 * Strictly decoupled from the single-satellite LEO RTOD core (cs_leo.h).
 * Stateless Pure C99 | 0 B Heap | Strict IEEE-754 FP64 | 5 Exported Symbols.
 */
#ifndef CS_OISL_H
#define CS_OISL_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CS_OISL_ABI_MAJOR 1u
#define CS_OISL_ABI_MINOR 0u
#define CS_OISL_ABI_PATCH 0u
#define CS_OISL_ABI_VERSION \
    ((CS_OISL_ABI_MAJOR << 16) | (CS_OISL_ABI_MINOR << 8) | CS_OISL_ABI_PATCH)

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(CS_OISL_BUILD_DLL)
    #define CS_OISL_API __declspec(dllexport)
  #elif defined(CS_OISL_USE_DLL)
    #define CS_OISL_API __declspec(dllimport)
  #else
    #define CS_OISL_API
  #endif
#elif defined(__GNUC__) || defined(__clang__)
  #if defined(CS_OISL_BUILD_SHARED)
    #define CS_OISL_API __attribute__((visibility("default")))
  #else
    #define CS_OISL_API
  #endif
#else
  #define CS_OISL_API
#endif

typedef enum cs_oisl_status {
    CS_OISL_OK              =  0,
    CS_OISL_ERR_NULL_PTR    = -1,
    CS_OISL_ERR_INVALID_ARG = -2,
    CS_OISL_ERR_OCCULTED    = -3, /* Optical path intersects Earth / atmosphere limb */
    CS_OISL_ERR_NO_CONVERGE = -4,
    CS_OISL_ERR_NUMERICAL   = -5
} cs_oisl_status_t;

typedef enum cs_oisl_oneway_mode {
    CS_OISL_ONEWAY_FIXED_TX = 0, /* Solve reception epoch for fixed emission epoch */
    CS_OISL_ONEWAY_FIXED_RX = 1  /* Solve emission epoch for fixed reception epoch */
} cs_oisl_oneway_mode_t;

/* Configurable OISL feature bitmask */
#define CS_OISL_FEAT_SHAPIRO_EARTH (1u << 0) /* Earth gravitational signal delay */
#define CS_OISL_FEAT_SHAPIRO_SUN   (1u << 1) /* Optional solar gravitational signal delay */
#define CS_OISL_FEAT_J2_POTENTIAL  (1u << 2) /* Earth oblateness potential term */
#define CS_OISL_FEAT_LIMB_CHECK    (1u << 3) /* Earth / atmosphere occultation guard */
#define CS_OISL_FEAT_TT_GEOID_REF  (1u << 4) /* Geoid TT/GPS clock reference scale */
#define CS_OISL_FEAT_DEFAULT       (CS_OISL_FEAT_SHAPIRO_EARTH | CS_OISL_FEAT_J2_POTENTIAL | \
                                    CS_OISL_FEAT_LIMB_CHECK    | CS_OISL_FEAT_TT_GEOID_REF)

typedef struct cs_oisl_config {
    uint32_t abi_version;
    uint32_t feature_flags;
    double gm_earth_m3_s2;
    double re_earth_m;
    double j2_earth;
    double w0_geoid_m2_s2;
    double limb_mask_alt_m;
    uint32_t has_sun_pos;
    uint32_t max_iter;
    double sun_pos_eci[3];
    double conv_tol_s;
} cs_oisl_config_t;

/* Instantaneous ECI kinematic state at coordinate epoch t_epoch_s */
typedef struct cs_oisl_state {
    double t_epoch_s;
    double pos_eci[3];
    double vel_eci[3];
    double acc_eci[3];
    uint32_t has_acc;
    uint32_t reserved;
    double clk_drift_osc_sps;
} cs_oisl_state_t;

/* One-way optical link light-time, geometry, and point-ahead solution */
typedef struct cs_oisl_oneway_result {
    double t_tx_s;
    double t_rx_s;
    double tau_coord_s;
    double rho_geom_m;
    double shapiro_earth_s;
    double shapiro_sun_s;
    double los_tx2rx_eci[3];
    double r_tx_at_t1[3];
    double v_tx_at_t1[3];
    double r_rx_at_t2[3];
    double v_rx_at_t2[3];
    double min_limb_alt_m;
    double paa_rad;
    uint32_t occulted;
    uint32_t iterations;
} cs_oisl_oneway_result_t;

/* One-way relativistic optical frequency shift result */
typedef struct cs_oisl_doppler_result {
    double freq_ratio;
    double total_frac_shift;
    double delta_nu_hz;
    double nu_rx_hz;
    double doppler_1st_frac;
    double doppler_kin2_frac;
    double grav_redshift_frac;
    double shapiro_rate_frac;
    double dt1_over_dt2;
    double dtau_tx_over_dt;
    double dtau_rx_over_dt;
} cs_oisl_doppler_result_t;

/* Two-way optical time transfer & ranging input */
typedef struct cs_oisl_twoway_input {
    cs_oisl_state_t sat_a;
    cs_oisl_state_t sat_b;
    double t_tx_ab_nom_s;
    double t_tx_ba_nom_s;
    double dt_ab_meas_s;
    double dt_ba_meas_s;
    double t_ref_out_s;
} cs_oisl_twoway_input_t;

/* Two-way optical time transfer & ranging solution */
typedef struct cs_oisl_twoway_result {
    double t_ref_s;
    double clk_offset_ba_s;
    double clk_offset_naive_s;
    double asym_correction_s;
    double tau_ab_coord_s;
    double tau_ba_coord_s;
    double flight_asym_s;
    double range_2way_meas_m;
    double range_2way_model_m;
    double range_residual_m;
    double rate_a_total_sps;
    double rate_b_total_sps;
    cs_oisl_oneway_result_t link_ab;
    cs_oisl_oneway_result_t link_ba;
} cs_oisl_twoway_result_t;

/* =========================================================================
 * 5 Exported Public C99 ABI Symbols
 * ========================================================================= */
CS_OISL_API uint32_t cs_oisl_get_abi_version(void);

CS_OISL_API cs_oisl_status_t cs_oisl_default_config(
    cs_oisl_config_t *out_cfg
);

CS_OISL_API cs_oisl_status_t cs_oisl_solve_oneway(
    const cs_oisl_config_t *cfg,
    const cs_oisl_state_t *tx_state,
    const cs_oisl_state_t *rx_state,
    cs_oisl_oneway_mode_t mode,
    cs_oisl_oneway_result_t *out_res
);

CS_OISL_API cs_oisl_status_t cs_oisl_compute_doppler(
    const cs_oisl_config_t *cfg,
    const cs_oisl_state_t *tx_at_t1,
    const cs_oisl_state_t *rx_at_t2,
    double nu_tx_hz,
    cs_oisl_doppler_result_t *out_dop
);

CS_OISL_API cs_oisl_status_t cs_oisl_solve_twoway_sync(
    const cs_oisl_config_t *cfg,
    const cs_oisl_twoway_input_t *input,
    cs_oisl_twoway_result_t *out_sync
);

#ifdef __cplusplus
}
#endif

#endif /* CS_OISL_H */
