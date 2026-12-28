/* examples/quickstart_oisl_c99.c
 * Minimal Stateless C99 Integration Template for CoreScalar OISL Module (v1.0)
 * Link against standalone libcs_oisl.so (5 exported symbols, 0 B Heap).
 */
#include "cs_oisl.h"
#include <stdio.h>
#include <string.h>

int main(void) {
    printf("CoreScalar OISL ABI: 0x%06X\n", cs_oisl_get_abi_version());

    cs_oisl_config_t cfg;
    cs_oisl_default_config(&cfg);

    cs_oisl_state_t sat_a, sat_b;
    memset(&sat_a, 0, sizeof(sat_a));
    memset(&sat_b, 0, sizeof(sat_b));

    sat_a.t_epoch_s = 0.0;
    sat_a.pos_eci[0] = 6878136.3;  sat_a.pos_eci[1] = 0.0;       sat_a.pos_eci[2] = 0.0;
    sat_a.vel_eci[0] = 0.0;        sat_a.vel_eci[1] = 7612.6;    sat_a.vel_eci[2] = 0.0;

    sat_b.t_epoch_s = 0.0;
    sat_b.pos_eci[0] = 6875500.0;  sat_b.pos_eci[1] = 190000.0;  sat_b.pos_eci[2] = 0.0;
    sat_b.vel_eci[0] = -210.0;     sat_b.vel_eci[1] = 7610.0;    sat_b.vel_eci[2] = 0.0;

    cs_oisl_oneway_result_t link;
    cs_oisl_status_t st = cs_oisl_solve_oneway(&cfg, &sat_a, &sat_b,
                                               CS_OISL_ONEWAY_FIXED_TX, &link);
    if (st == CS_OISL_OK) {
        printf("1-Way Range: %.3f km | Flight Time: %.6f ms | PAA: %.3f urad\n",
               link.rho_geom_m * 1e-3, link.tau_coord_s * 1e3, link.paa_rad * 1e6);

        cs_oisl_state_t tx_t1 = sat_a, rx_t2 = sat_b;
        tx_t1.t_epoch_s = link.t_tx_s;
        rx_t2.t_epoch_s = link.t_rx_s;
        memcpy(tx_t1.pos_eci, link.r_tx_at_t1, sizeof(tx_t1.pos_eci));
        memcpy(tx_t1.vel_eci, link.v_tx_at_t1, sizeof(tx_t1.vel_eci));
        memcpy(rx_t2.pos_eci, link.r_rx_at_t2, sizeof(rx_t2.pos_eci));
        memcpy(rx_t2.vel_eci, link.v_rx_at_t2, sizeof(rx_t2.vel_eci));

        cs_oisl_doppler_result_t dop;
        if (cs_oisl_compute_doppler(&cfg, &tx_t1, &rx_t2, 281.63e12, &dop) == CS_OISL_OK) {
            printf("Optical Carrier Shift @ 1064.5 nm: %.3f MHz (frac=%.6e)\n",
                   dop.delta_nu_hz * 1e-6, dop.total_frac_shift);
        }
    }
    return 0;
}
