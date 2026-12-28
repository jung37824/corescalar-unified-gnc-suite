/* include/cs_adcs.h
 * CoreScalar Satellite ADCS Engine - Public C99 ABI
 * Pure C99 | 0 B Heap | 64-Byte Aligned Static Arena | IEEE-754 FP64
 * Native ECI(GCRF) & Scalar-First Hamilton Quaternion Alignment with cs_leo.h / cs_oisl.h
 */
#ifndef CS_ADCS_H
#define CS_ADCS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CS_ADCS_ABI_MAJOR 1u
#define CS_ADCS_ABI_MINOR 1u
#define CS_ADCS_ABI_PATCH 0u
#define CS_ADCS_ABI_VERSION \
    ((CS_ADCS_ABI_MAJOR << 16) | (CS_ADCS_ABI_MINOR << 8) | CS_ADCS_ABI_PATCH)

#define CS_ADCS_WORKSPACE_ALIGN 64u
#define CS_ADCS_MAX_ST_HEADS    2u
#define CS_ADCS_MAX_RW          4u

#if defined(CS_ADCS_BUILD_LITE)
  #define CS_ADCS_MAX_STATE_DIM  6u
  #define CS_ADCS_MAX_IGRF_DEG   8u
  #define CS_ADCS_ENABLE_PRO     0u
#else
  #define CS_ADCS_MAX_STATE_DIM  9u
  #define CS_ADCS_MAX_IGRF_DEG   13u
  #define CS_ADCS_ENABLE_PRO     1u
#endif

#if defined(_WIN32) || defined(__CYGWIN__)
  #if defined(CS_ADCS_BUILD_DLL)
    #define CS_ADCS_API __declspec(dllexport)
  #elif defined(CS_ADCS_USE_DLL)
    #define CS_ADCS_API __declspec(dllimport)
  #else
    #define CS_ADCS_API
  #endif
#elif defined(__GNUC__) || defined(__clang__)
  #if defined(CS_ADCS_BUILD_SHARED)
    #define CS_ADCS_API __attribute__((visibility("default")))
  #else
    #define CS_ADCS_API
  #endif
#else
  #define CS_ADCS_API
#endif

/* Status codes aligned with cs_leo_status_t */
typedef enum cs_adcs_status {
    CS_ADCS_OK                  = 0,
    CS_ADCS_ERR_NULL_PTR        = -1,
    CS_ADCS_ERR_INVALID_ARG     = -2,
    CS_ADCS_ERR_ALIGN           = -3,
    CS_ADCS_ERR_WORKSPACE_SMALL = -4,
    CS_ADCS_ERR_NOT_INITIALIZED = -5,
    CS_ADCS_ERR_NO_ATT_LOCK     = -6,
    CS_ADCS_ERR_NUMERICAL       = -7,
    CS_ADCS_ERR_IGRF_MODEL      = -8,
    CS_ADCS_ERR_LICENSE_INVALID = -100,
    CS_ADCS_ERR_LICENSE_EXPIRED = -101
} cs_adcs_status_t;

/* 5-mode operational FSM */
typedef enum cs_adcs_mode {
    CS_ADCS_MODE_DETUMBLE = 0,
    CS_ADCS_MODE_SAFE     = 1,
    CS_ADCS_MODE_COARSE   = 2,
    CS_ADCS_MODE_NOMINAL  = 3,
    CS_ADCS_MODE_SLEW     = 4
} cs_adcs_mode_t;

/* Mission guidance target types */
typedef enum cs_adcs_guide_type {
    CS_ADCS_GUIDE_INERTIAL     = 0, /* Fixed target q_d^i */
    CS_ADCS_GUIDE_NADIR_LVLH   = 1, /* Local Vertical Local Horizontal */
    CS_ADCS_GUIDE_SUN_POINTING = 2, /* Solar-array normal toward Sun */
    CS_ADCS_GUIDE_GROUND_ECEF  = 3, /* Ground station / target tracking */
    CS_ADCS_GUIDE_OISL_LINK    = 4  /* Precision OISL peer pointing (+ PAA) */
} cs_adcs_guide_type_t;

/* Active estimator branch */
typedef enum cs_adcs_est_mode {
    CS_ADCS_EST_UNINIT     = 0,
    CS_ADCS_EST_TRIAD_INIT = 1,
    CS_ADCS_EST_QUEST_INIT = 2,
    CS_ADCS_EST_MEKF_6D    = 3,
    CS_ADCS_EST_MEKF_9D_GL = 4  /* 9D Gyroless dynamics fallback */
} cs_adcs_est_mode_t;

/* Feature flags */
#define CS_ADCS_FEAT_UD_FILTER    (1u << 0) /* Bierman UD factorization (else Joseph) */
#define CS_ADCS_FEAT_DOB          (1u << 1) /* 3D momentum disturbance observer */
#define CS_ADCS_FEAT_GYROLESS     (1u << 2) /* Auto 9D gyroless switchover on gyro fault */
#define CS_ADCS_FEAT_RW_NULLSP    (1u << 3) /* 4-RW null-space bias / equalization */
#define CS_ADCS_FEAT_RW_RECONFIG  (1u << 4) /* Precomputed 3-RW fault reconfiguration */
#define CS_ADCS_FEAT_MTQ_FF       (1u << 5) /* Disturbance-free MTQ->RW feedforward */
#define CS_ADCS_FEAT_IGG3_NIS     (1u << 6) /* IGG-III + inversion-free chi2 NIS FDIR */
#define CS_ADCS_FEAT_DEFAULT_PRO  (0x7Fu)
#define CS_ADCS_FEAT_DEFAULT_LITE (CS_ADCS_FEAT_UD_FILTER | CS_ADCS_FEAT_IGG3_NIS)

/* Fault / alert bitmask */
#define CS_ADCS_FAULT_GYRO        (1u << 0)
#define CS_ADCS_FAULT_ST0         (1u << 1)
#define CS_ADCS_FAULT_ST1         (1u << 2)
#define CS_ADCS_FAULT_TAM         (1u << 3)
#define CS_ADCS_FAULT_SUN         (1u << 4)
#define CS_ADCS_FAULT_RW0         (1u << 5)
#define CS_ADCS_FAULT_RW1         (1u << 6)
#define CS_ADCS_FAULT_RW2         (1u << 7)
#define CS_ADCS_FAULT_RW3         (1u << 8)
#define CS_ADCS_ALERT_ECLIPSE     (1u << 16)
#define CS_ADCS_ALERT_ST_BLIND    (1u << 17)
#define CS_ADCS_ALERT_MTQ_ACTIVE  (1u << 18)
#define CS_ADCS_ALERT_OISL_OCC    (1u << 19) /* Earth-limb occultation hold */

typedef struct cs_adcs_ctx cs_adcs_ctx_t;

/* License blob identical in binary layout to cs_leo_license_blob_t */
typedef struct cs_adcs_license_blob {
    const uint8_t *data;
    size_t         size;
    uint64_t       device_id;
} cs_adcs_license_blob_t;

/* Static Pines-IGRF Gauss coefficient table (stored in ROM / flash) */
typedef struct cs_adcs_igrf_model {
    uint32_t      max_degree;   /* <= CS_ADCS_MAX_IGRF_DEG */
    uint32_t      reserved;
    double        ref_radius_m; /* 6371200.0 m */
    double        epoch_year;   /* e.g., 2025.0 */
    const double *g_nm;         /* Triangular-packed g_n^m [nT] */
    const double *h_nm;         /* Triangular-packed h_n^m [nT] */
    const double *dg_nm_yr;     /* Optional secular variation [nT/yr] (NULL ok) */
    const double *dh_nm_yr;     /* Optional secular variation [nT/yr] (NULL ok) */
} cs_adcs_igrf_model_t;

/* Static configuration (Zero-Heap) */
typedef struct cs_adcs_config {
    uint32_t abi_version;
    uint32_t feature_flags;
    uint32_t igrf_degree;               /* <= CS_ADCS_MAX_IGRF_DEG */
    uint32_t num_rw;                    /* 0 (MTQ-only Lite), 3, or 4 (pyramid) */
    uint32_t num_st_heads;              /* 0, 1, or 2 */
    uint32_t reserved0;

    const cs_adcs_igrf_model_t *igrf_model;

    /* Spacecraft inertia J [kg*m^2] (row-major 3x3) & actuator geometry */
    double inertia_b[9];
    double rw_axes_b[CS_ADCS_MAX_RW * 3];  /* Unit axes w_j^b (4 x 3 row-major) */
    double rw_inertia_kgm2[CS_ADCS_MAX_RW];/* Rotor axial inertias I_{w,j} */
    double rw_max_torque_nm[CS_ADCS_MAX_RW];
    double rw_max_mom_nms[CS_ADCS_MAX_RW];
    double rw_null_bias_nms;               /* h_{null,ref} (>0 avoids zero-crossing) */
    double rw_null_gain;                   /* k_null */
    double mtq_max_dipole_am2[3];          /* m_{max,j} [A*m^2] */
    double mtq_duty_max;                   /* Max duty cycle d_mtq (e.g., 0.8) */
    double mtq_settle_s;                   /* Coil decay settling time t_settle [s] */

    /* Sensor mounting quaternions (sensor -> body, scalar-first) & boresights */
    double q_st_to_b[CS_ADCS_MAX_ST_HEADS][4];
    double st_bore_b[CS_ADCS_MAX_ST_HEADS][3];
    double st_sun_excl_rad;                /* Sun baffle exclusion (e.g., 0.61 rad) */
    double st_earth_excl_rad;              /* Earth-limb margin (e.g., 0.44 rad) */
    double st_blur_rate_rps;               /* Slew-blur cutoff omega_blur [rad/s] */

    /* MEKF / DOB / FDIR parameters */
    double gyro_arw_rad_rt_s;              /* sigma_v [rad/sqrt(s)] */
    double gyro_rrw_rad_s_rt_s;            /* sigma_u [rad/s^(3/2)] */
    double dob_bandwidth_rps;              /* lambda_d [rad/s] */
    double dist_tau_s;                     /* 9D gyroless disturbance correlation tau_d */
    double igg3_k0;                        /* Default: 2.5 */
    double igg3_k1;                        /* Default: 4.5 */
    double tam_norm_gate;                  /* Default: 0.18 */

    /* Controller & slew saturation parameters */
    double ctrl_wn_rps;                    /* Eigenaxis natural freq omega_n [rad/s] */
    double ctrl_zeta;                      /* Damping ratio zeta (0.707-1.0) */
    double slew_max_rate_rps;              /* omega_max [rad/s] */
    double slew_max_torque_nm;             /* tau_max [N*m] */
    double slew_brake_margin;              /* eta_brk (0.5-0.75) */
    double bdot_gain_kb;                   /* <=0 auto-computes Avanzini-Giulietti */
    double dump_gain_kh;                   /* MTQ momentum dumping gain k_h */
    double bdot_lpf_tau_s;                 /* B-dot derivative LPF time constant tau_f */
} cs_adcs_config_t;

/* -------------------------------------------------------------------------
 * Direct-Coupling Bridge Structs for CoreScalar LEO RTOD & OISL
 * ------------------------------------------------------------------------- */

/* A. LEO RTOD -> ADCS Orbit & Time Feed (1:1 mapping from cs_leo_solution_t) */
typedef struct cs_adcs_orbit_feed {
    uint32_t gps_week;          /* Matches cs_leo_solution_t.gps_week */
    uint32_t orbit_valid;       /* 1 if RTOD status >= WLS_INIT / PROP_ONLY */
    double   gps_tow_s;         /* Matches cs_leo_solution_t.gps_tow_s */
    double   pos_eci[3];        /* ECI(GCRF) position [m] */
    double   vel_eci[3];        /* ECI(GCRF) velocity [m/s] */
    double   pos_ecef[3];       /* ECEF position [m] (direct input to Pines-IGRF) */
    double   vel_ecef[3];       /* ECEF velocity [m/s] */
    double   era_rad;           /* Optional Earth Rotation Angle [rad] */
    uint32_t has_era;           /* 0: derive ERA/ECI<->ECEF from gps_week/tow + EOP */
    uint32_t eop_valid;         /* Optional EOP matching cs_leo_epoch_input_t */
    double   tai_minus_utc_s;
    double   ut1_minus_utc_s;
    double   xp_rad;
    double   yp_rad;
} cs_adcs_orbit_feed_t;

/* B. ADCS -> LEO RTOD Attitude Feedback (directly feeds cs_leo_epoch_input_t) */
typedef struct cs_adcs_rtod_att_out {
    uint32_t gps_week;
    uint32_t att_valid;         /* Maps 1:1 to cs_leo_epoch_input_t.att_valid */
    double   gps_tow_s;
    double   att_q_b2eci[4];    /* Scalar-first [w,x,y,z] Body->ECI */
    double   omega_b_rps[3];    /* Bias-corrected body angular rate [rad/s] */
    double   att_sigma_rad[3];  /* 3-axis 1-sigma attitude uncertainty [rad] */
    uint32_t slew_active;       /* 1 during rapid slew (hint for RTOD wind-up tracking) */
    uint32_t est_mode;          /* cs_adcs_est_mode_t */
} cs_adcs_rtod_att_out_t;

/* C. CoreScalar OISL -> ADCS Target Link Feed */
#define CS_ADCS_OISL_FLAG_LOS_PRECOMP  (1u << 0) /* 1: los_tx2rx_eci 1PN/PAA solved */
#define CS_ADCS_OISL_FLAG_HAS_PEER_ACC (1u << 1) /* 1: peer_acc_eci populated */

typedef struct cs_adcs_oisl_target {
    double   t_epoch_s;         /* Coordinate epoch [s] */
    double   los_tx2rx_eci[3];  /* Unit vector from cs_oisl_oneway_result_t.los_tx2rx_eci */
    double   paa_rad;           /* Point-Ahead Angle [rad] */
    double   peer_pos_eci[3];   /* Peer ECI position [m] */
    double   peer_vel_eci[3];   /* Peer ECI velocity [m/s] */
    double   peer_acc_eci[3];   /* Optional peer ECI acceleration [m/s^2] */
    double   boresight_b[3];    /* Optical terminal boresight unit vector in body frame */
    double   sec_ref_eci[3];    /* Secondary reference axis (0 = auto) */
    uint32_t occulted;          /* Matches cs_oisl_oneway_result_t.occulted (1 = hold) */
    uint32_t flags;             /* CS_ADCS_OISL_FLAG_* */
} cs_adcs_oisl_target_t;

/* -------------------------------------------------------------------------
 * Sensor Measurements, Guidance Command, Actuator Output & Telemetry
 * ------------------------------------------------------------------------- */

typedef struct cs_adcs_gyro_meas {
    double   omega_b_rps[3];    /* Raw 3-axis gyro rate [rad/s] */
    uint32_t valid;
    uint32_t reserved;
} cs_adcs_gyro_meas_t;

typedef struct cs_adcs_st_meas {
    double   q_s2eci[4];        /* Star-tracker sensor->ECI quaternion [w,x,y,z] */
    double   sigma_perp_rad;    /* Cross-boresight 1-sigma [rad] */
    double   sigma_roll_rad;    /* Boresight roll 1-sigma [rad] */
    uint32_t valid;
    uint32_t quality_flags;     /* Hardware quality / tracking flag */
} cs_adcs_st_meas_t;

typedef struct cs_adcs_tam_meas {
    double   mag_b_tesla[3];    /* Calibrated 3-axis magnetic field [T] */
    double   sigma_dir_rad;     /* Direction unit-vector 1-sigma [rad] */
    uint32_t valid;
    uint32_t mtq_quiet_window;  /* 1: measured after MTQ coil settle time */
} cs_adcs_tam_meas_t;

typedef struct cs_adcs_sun_meas {
    double   sun_dir_b[3];      /* Measured unit Sun vector in body frame */
    double   sigma_dir_rad;     /* Direction 1-sigma [rad] */
    uint32_t valid;
    uint32_t reserved;
} cs_adcs_sun_meas_t;

typedef struct cs_adcs_rw_meas {
    double   omega_rw_rps[CS_ADCS_MAX_RW]; /* Wheel tachometer speeds [rad/s] */
    uint32_t valid_mask;                   /* Bit j = wheel j telemetry valid */
    uint32_t reserved;
} cs_adcs_rw_meas_t;

/* Unified epoch sensor bundle (all optional pointers NULL-safe) */
typedef struct cs_adcs_sensor_input {
    double                      dt_s;          /* Step interval dt [s] */
    const cs_adcs_orbit_feed_t *orbit_opt;     /* From CoreScalar LEO RTOD */
    const cs_adcs_gyro_meas_t  *gyro_opt;
    const cs_adcs_st_meas_t    *st_opt;        /* Array of length num_st_heads */
    const cs_adcs_tam_meas_t   *tam_opt;
    const cs_adcs_sun_meas_t   *sun_opt;
    const cs_adcs_rw_meas_t    *rw_opt;
    uint32_t                    low_power_flag;/* 1: force SAFE mode demotion */
    uint32_t                    reserved;
} cs_adcs_sensor_input_t;

/* Mission guidance command */
typedef struct cs_adcs_guidance_cmd {
    cs_adcs_guide_type_t         type;
    uint32_t                     force_mode_override; /* 0: auto FSM, >0: mode+1 */
    double                       q_target_b2eci[4];   /* Used for GUIDE_INERTIAL */
    double                       ground_target_ecef[3];/* Used for GUIDE_GROUND_ECEF */
    double                       primary_axis_b[3];   /* Body axis to point at target */
    const cs_adcs_oisl_target_t *oisl_opt;            /* Used for GUIDE_OISL_LINK */
} cs_adcs_guidance_cmd_t;

/* Actuator command output */
typedef struct cs_adcs_act_cmd {
    double   rw_torque_nm[CS_ADCS_MAX_RW]; /* Motor torque tau_w [N*m] */
    double   mtq_dipole_am2[3];            /* Magnetic dipole m_cmd [A*m^2] */
    double   mtq_duty_cycle;               /* Scheduled duty [0.0..d_mtq] */
    double   body_torque_cmd_nm[3];        /* Net control torque tau_cmd [N*m] */
    uint32_t rw_active_mask;               /* Bitmask of healthy active wheels */
    uint32_t mtq_dump_active;              /* 1: momentum dumping / B-dot active */
} cs_adcs_act_cmd_t;

/* Complete ADCS step solution */
typedef struct cs_adcs_solution {
    cs_adcs_mode_t       mode;
    cs_adcs_est_mode_t   est_mode;
    uint32_t             fault_flags;      /* CS_ADCS_FAULT_* | CS_ADCS_ALERT_* */
    uint32_t             att_valid;

    double               q_b2eci[4];       /* Estimated Body->ECI [w,x,y,z] */
    double               omega_b_rps[3];   /* Estimated body angular rate [rad/s] */
    double               gyro_bias_rps[3]; /* Estimated gyro bias [rad/s] */
    double               dist_torque_nm[3];/* DOB / 9D estimated external torque [N*m] */
    double               att_sigma_rad[3]; /* 1-sigma attitude error [rad] */

    double               q_err[4];         /* Shortest-path error quaternion q_e */
    double               pointing_err_rad; /* Eigenaxis pointing error theta_e [rad] */
    double               eclipse_nu;       /* Sunlit factor nu in [0, 1] */
    double               last_nis;         /* Matrix-inversion-free chi2 NIS */

    cs_adcs_act_cmd_t    act;
} cs_adcs_solution_t;

/* Static diagnostics (mirrors cs_leo_diagnostics_t) */
typedef struct cs_adcs_diagnostics {
    size_t   workspace_bytes_used;
    uint64_t total_steps;
    uint64_t heap_alloc_bytes;             /* Structurally guaranteed 0 */
    uint64_t fdir_sensor_rejects;
    uint32_t mode_transitions;
    uint32_t gyroless_entries;
    uint32_t rw_reconfig_active;
    uint32_t failed_rw_index;              /* 0..3 when reconfigured, 0xFF none */
} cs_adcs_diagnostics_t;

/* Core Lifecycle & Execution API (8 Exported Symbols) */
CS_ADCS_API uint32_t cs_adcs_get_abi_version(void);

CS_ADCS_API cs_adcs_status_t cs_adcs_default_config(
    uint32_t num_rw,
    uint32_t num_st_heads,
    cs_adcs_config_t *out_cfg
);

CS_ADCS_API size_t cs_adcs_workspace_size(
    const cs_adcs_config_t *cfg
);

CS_ADCS_API cs_adcs_status_t cs_adcs_init(
    void *workspace_mem,
    size_t workspace_bytes,
    const cs_adcs_config_t *cfg,
    const cs_adcs_license_blob_t *license_opt,
    cs_adcs_ctx_t **out_ctx
);

CS_ADCS_API cs_adcs_status_t cs_adcs_reset(
    cs_adcs_ctx_t *ctx
);

CS_ADCS_API cs_adcs_status_t cs_adcs_step(
    cs_adcs_ctx_t *ctx,
    const cs_adcs_sensor_input_t *sensors,
    const cs_adcs_guidance_cmd_t *guide_opt,
    cs_adcs_solution_t *out_sol
);

CS_ADCS_API cs_adcs_status_t cs_adcs_get_rtod_att(
    const cs_adcs_ctx_t *ctx,
    uint32_t gps_week,
    double target_gps_tow_s,
    cs_adcs_rtod_att_out_t *out_att
);

CS_ADCS_API cs_adcs_status_t cs_adcs_get_diagnostics(
    const cs_adcs_ctx_t *ctx,
    cs_adcs_diagnostics_t *out_diag
);

#ifdef __cplusplus
}
#endif
#endif /* CS_ADCS_H */
