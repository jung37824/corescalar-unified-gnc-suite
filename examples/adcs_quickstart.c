/* examples/adcs_quickstart.c
 * CoreScalar Satellite ADCS Engine (v1.0.0) - Zero-Heap C99 Quickstart
 * Uses ONLY the public C99 ABI headers (cs_adcs.h + cs_adcs_gnc_bridge.h).
 */
#include <stdio.h>
#include <string.h>
#include <math.h>
#include "cs_adcs.h"
#include "cs_adcs_gnc_bridge.h"

/* 64-byte aligned static SRAM arena (zero malloc / free) */
#if defined(__GNUC__) || defined(__clang__)
static uint8_t g_adcs_arena[24576] __attribute__((aligned(64)));
#else
static uint8_t g_adcs_arena[24576];
#endif

int main(void) {
    const uint32_t is_pro = CS_ADCS_ENABLE_PRO;
    const uint32_t num_rw = is_pro ? 4u : 0u;
    const uint32_t num_st = is_pro ? 2u : 0u;

    cs_adcs_config_t cfg;
    if (cs_adcs_default_config(num_rw, num_st, &cfg) != CS_ADCS_OK) {
        fprintf(stderr, "cs_adcs_default_config failed\n");
        return 1;
    }

    const size_t req_bytes = cs_adcs_workspace_size(&cfg);
    cs_adcs_ctx_t *ctx = NULL;
    if (cs_adcs_init(g_adcs_arena, sizeof(g_adcs_arena), &cfg, NULL, &ctx) != CS_ADCS_OK) {
        fprintf(stderr, "cs_adcs_init failed\n");
        return 1;
    }

    /* Zero-copy ephemeris feed from CoreScalar LEO RTOD */
    const double r_eci[3]  = { 6868000.0, 0.0, 0.0 };
    const double v_eci[3]  = { 0.0, 7618.0, 0.0 };
    const double r_ecef[3] = { 6868000.0, 0.0, 0.0 };
    const double v_ecef[3] = { 0.0, 7618.0, 0.0 };
    cs_adcs_orbit_feed_t orbit;
    cs_gnc_orbit_from_leo(2347u, 1000.0, r_eci, v_eci, r_ecef, v_ecef, 1u, &orbit);

    cs_adcs_gyro_meas_t gyro;
    memset(&gyro, 0, sizeof(gyro));
    gyro.omega_b_rps[1] = -0.001109;
    gyro.valid = 1u;

    cs_adcs_st_meas_t st[2];
    memset(st, 0, sizeof(st));
    for (uint32_t h = 0u; h < 2u; ++h) {
        memcpy(st[h].q_s2eci, cfg.q_st_to_b[h], sizeof(st[h].q_s2eci));
        st[h].sigma_perp_rad = 2.4e-5;
        st[h].sigma_roll_rad = 1.9e-4;
        st[h].valid = 1u;
    }

    cs_adcs_rw_meas_t rw;
    memset(&rw, 0, sizeof(rw));
    rw.valid_mask = (num_rw > 0u) ? ((1u << num_rw) - 1u) : 0u;
    for (uint32_t j = 0u; j < num_rw; ++j) {
        rw.omega_rw_rps[j] = 40.0;
    }

    cs_adcs_sensor_input_t inp;
    memset(&inp, 0, sizeof(inp));
    inp.dt_s = 0.1;
    inp.orbit_opt = &orbit;
    inp.gyro_opt = &gyro;
    inp.st_opt = (num_st > 0u) ? st : NULL;
    inp.rw_opt = (num_rw > 0u) ? &rw : NULL;

    cs_adcs_guidance_cmd_t gcmd;
    memset(&gcmd, 0, sizeof(gcmd));
    gcmd.type = CS_ADCS_GUIDE_NADIR_LVLH;

    cs_adcs_solution_t sol;
    if (cs_adcs_step(ctx, &inp, &gcmd, &sol) != CS_ADCS_OK) {
        fprintf(stderr, "cs_adcs_step failed\n");
        return 1;
    }

    /* Export attitude quaternion to CoreScalar LEO RTOD (+0.5 s look-ahead) */
    cs_adcs_rtod_att_out_t rtod_att;
    double leo_q[4] = { 1.0, 0.0, 0.0, 0.0 };
    uint32_t leo_valid = 0u;
    (void)cs_adcs_get_rtod_att(ctx, 2347u, 1000.5, &rtod_att);
    cs_gnc_apply_att_to_leo(&rtod_att, leo_q, &leo_valid);

    cs_adcs_diagnostics_t diag;
    (void)cs_adcs_get_diagnostics(ctx, &diag);

    printf("[Quickstart %s] ABI=0x%08x | SRAM=%zu B (%.2f KB) | Heap=%llu B | att_valid=%u | mode=%d | RTOD_q_valid=%u\n",
           is_pro ? "ADCS-Pro" : "ADCS-Lite",
           cs_adcs_get_abi_version(),
           req_bytes, (double)req_bytes / 1024.0,
           (unsigned long long)diag.heap_alloc_bytes,
           sol.att_valid, (int)sol.mode, leo_valid);
    return 0;
}
