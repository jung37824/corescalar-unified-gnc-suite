/* include/cs_adcs_gnc_bridge.h
 * Header-Only Zero-Copy Glue for CoreScalar GNC Suite
 * Links: cs_leo.h (v1.1.0) <-> cs_oisl.h (v1.0.0) <-> cs_adcs.h (v1.0.0)
 */
#ifndef CS_ADCS_GNC_BRIDGE_H
#define CS_ADCS_GNC_BRIDGE_H

#include "cs_adcs.h"

/* Forward declarations of peer library structs (no header include required) */
typedef struct cs_leo_solution cs_leo_solution_t;
typedef struct cs_leo_epoch_input cs_leo_epoch_input_t;
typedef struct cs_oisl_oneway_result cs_oisl_oneway_result_t;

/* Bridge 1: LEO RTOD Navigation Solution -> ADCS Ephemeris Feed */
static inline void cs_gnc_orbit_from_leo(
    const uint32_t gps_week,
    const double gps_tow_s,
    const double pos_eci[3],
    const double vel_eci[3],
    const double pos_ecef[3],
    const double vel_ecef[3],
    const uint32_t status_flags,
    cs_adcs_orbit_feed_t *out_feed)
{
    if (!out_feed || !pos_eci || !vel_eci || !pos_ecef || !vel_ecef) {
        return;
    }
    out_feed->gps_week = gps_week;
    out_feed->gps_tow_s = gps_tow_s;
    out_feed->pos_eci[0] = pos_eci[0];
    out_feed->pos_eci[1] = pos_eci[1];
    out_feed->pos_eci[2] = pos_eci[2];
    out_feed->vel_eci[0] = vel_eci[0];
    out_feed->vel_eci[1] = vel_eci[1];
    out_feed->vel_eci[2] = vel_eci[2];
    out_feed->pos_ecef[0] = pos_ecef[0];
    out_feed->pos_ecef[1] = pos_ecef[1];
    out_feed->pos_ecef[2] = pos_ecef[2];
    out_feed->vel_ecef[0] = vel_ecef[0];
    out_feed->vel_ecef[1] = vel_ecef[1];
    out_feed->vel_ecef[2] = vel_ecef[2];
    out_feed->orbit_valid = (status_flags >= 1u) ? 1u : 0u;
    out_feed->era_rad = 0.0;
    out_feed->has_era = 0u;
    out_feed->eop_valid = 0u;
    out_feed->tai_minus_utc_s = 0.0;
    out_feed->ut1_minus_utc_s = 0.0;
    out_feed->xp_rad = 0.0;
    out_feed->yp_rad = 0.0;
}

/* Bridge 2: ADCS Solution -> LEO RTOD Antenna Phase Center & Wind-up Feed */
static inline void cs_gnc_apply_att_to_leo(
    const cs_adcs_rtod_att_out_t *att,
    double out_att_q_b2eci[4],
    uint32_t *out_att_valid)
{
    if (!att || !out_att_q_b2eci || !out_att_valid) {
        return;
    }
    out_att_q_b2eci[0] = att->att_q_b2eci[0];
    out_att_q_b2eci[1] = att->att_q_b2eci[1];
    out_att_q_b2eci[2] = att->att_q_b2eci[2];
    out_att_q_b2eci[3] = att->att_q_b2eci[3];
    *out_att_valid = att->att_valid;
}

/* Bridge 3: OISL One-Way Solution -> ADCS Target Guidance Feed */
static inline void cs_gnc_target_from_oisl(
    const double t_tx_s,
    const double los_tx2rx_eci[3],
    const double paa_rad,
    const double r_rx_at_t2[3],
    const double v_rx_at_t2[3],
    const uint32_t occulted,
    const double boresight_b[3],
    cs_adcs_oisl_target_t *out_tgt)
{
    if (!out_tgt || !los_tx2rx_eci || !r_rx_at_t2 || !v_rx_at_t2) {
        return;
    }
    out_tgt->t_epoch_s = t_tx_s;
    out_tgt->los_tx2rx_eci[0] = los_tx2rx_eci[0];
    out_tgt->los_tx2rx_eci[1] = los_tx2rx_eci[1];
    out_tgt->los_tx2rx_eci[2] = los_tx2rx_eci[2];
    out_tgt->paa_rad = paa_rad;
    out_tgt->peer_pos_eci[0] = r_rx_at_t2[0];
    out_tgt->peer_pos_eci[1] = r_rx_at_t2[1];
    out_tgt->peer_pos_eci[2] = r_rx_at_t2[2];
    out_tgt->peer_vel_eci[0] = v_rx_at_t2[0];
    out_tgt->peer_vel_eci[1] = v_rx_at_t2[1];
    out_tgt->peer_vel_eci[2] = v_rx_at_t2[2];
    out_tgt->peer_acc_eci[0] = 0.0;
    out_tgt->peer_acc_eci[1] = 0.0;
    out_tgt->peer_acc_eci[2] = 0.0;
    if (boresight_b) {
        out_tgt->boresight_b[0] = boresight_b[0];
        out_tgt->boresight_b[1] = boresight_b[1];
        out_tgt->boresight_b[2] = boresight_b[2];
    } else {
        out_tgt->boresight_b[0] = 0.0;
        out_tgt->boresight_b[1] = 0.0;
        out_tgt->boresight_b[2] = 1.0;
    }
    out_tgt->sec_ref_eci[0] = 0.0;
    out_tgt->sec_ref_eci[1] = 0.0;
    out_tgt->sec_ref_eci[2] = 0.0;
    out_tgt->occulted = occulted;
    out_tgt->flags = CS_ADCS_OISL_FLAG_LOS_PRECOMP;
}

#endif /* CS_ADCS_GNC_BRIDGE_H */
