/* examples/gnc_suite_quickstart.c
 * Minimal public-ABI quickstart integrating CoreScalar LEO RTOD + OISL + ADCS
 * Compile: gcc -O3 -std=c99 -Iinclude gnc_suite_quickstart.c -L. -lcs_leo_pro -lcs_adcs_pro -lcs_oisl -lm -o gnc_quickstart
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "cs_leo.h"
#include "cs_oisl.h"
#include "cs_adcs.h"
#include "cs_adcs_gnc_bridge.h"

static uint8_t g_leo_ws[262144] __attribute__((aligned(64)));
static uint8_t g_adcs_ws[65536] __attribute__((aligned(64)));

int main(void) {
    cs_leo_config_t leo_cfg;
    cs_adcs_config_t adcs_cfg;
    cs_oisl_config_t oisl_cfg;

    cs_leo_default_config(CS_LEO_MODE_RTOD_IF, CS_LEO_EPHEM_PRECISE, &leo_cfg);
    cs_adcs_default_config(4u, 2u, &adcs_cfg);
    cs_oisl_default_config(&oisl_cfg);

    cs_leo_ctx_t *leo = NULL;
    cs_adcs_ctx_t *adcs = NULL;
    if (cs_leo_init(g_leo_ws, sizeof(g_leo_ws), &leo_cfg, NULL, &leo) != CS_LEO_OK ||
        cs_adcs_init(g_adcs_ws, sizeof(g_adcs_ws), &adcs_cfg, NULL, &adcs) != CS_ADCS_OK) {
        fprintf(stderr, "Engine initialization failed\n");
        return 1;
    }

    printf("CoreScalar Unified GNC Suite Quickstart\n");
    printf("ABI: LEO=0x%08x  OISL=0x%08x  ADCS=0x%08x\n",
           cs_leo_get_abi_version(), cs_oisl_get_abi_version(), cs_adcs_get_abi_version());
    printf("Combined Static SRAM: %zu B\n",
           cs_leo_workspace_size(&leo_cfg) + cs_adcs_workspace_size(&adcs_cfg) + sizeof(cs_oisl_config_t));

    /* Bridge 1: RTOD -> ADCS */
    cs_adcs_orbit_feed_t orb;
    const double r_a[3] = { 6868136.3, 0.0, 0.0 }, v_a[3] = { 0.0, 7612.6, 0.0 };
    cs_gnc_orbit_from_leo(2268u, 432000.0, r_a, v_a, r_a, v_a, 3u, &orb);

    /* Bridge 2: ADCS -> RTOD */
    cs_adcs_rtod_att_out_t att;
    double q_leo[4]; uint32_t att_ok = 0u;
    cs_adcs_get_rtod_att(adcs, 2268u, 432000.0, &att);
    cs_gnc_apply_att_to_leo(&att, q_leo, &att_ok);

    /* Bridge 3: OISL -> ADCS */
    cs_oisl_state_t tx = {0}, rx = {0};
    memcpy(tx.pos_eci, r_a, sizeof(r_a)); memcpy(tx.vel_eci, v_a, sizeof(v_a));
    rx.pos_eci[0] = 6868136.3; rx.pos_eci[1] = 220000.0;
    rx.vel_eci[0] = -243.9;    rx.vel_eci[1] = 7608.7;
    cs_oisl_oneway_result_t oisl_res;
    cs_oisl_solve_oneway(&oisl_cfg, &tx, &rx, CS_OISL_ONEWAY_FIXED_TX, &oisl_res);

    cs_adcs_oisl_target_t tgt;
    const double bore[3] = { 1.0, 0.0, 0.0 };
    cs_gnc_target_from_oisl(0.0, oisl_res.los_tx2rx_eci, oisl_res.paa_rad,
                            rx.pos_eci, rx.vel_eci, oisl_res.occulted, bore, &tgt);

    printf("OISL Shapiro Delay: %.4f mm | PAA: %.3f urad | Occulted: %u\n",
           oisl_res.shapiro_earth_s * 299792458.0 * 1e3, oisl_res.paa_rad * 1e6, oisl_res.occulted);
    return 0;
}
