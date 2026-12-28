/* examples/quickstart_leo_c99.c
 * Minimal Zero-Heap C99 Integration Template for CoreScalar LEO RTOD SDK (v1.1)
 * Link against libcs_leo_pro.so (or libcs_leo_lite.so with -DCS_LEO_BUILD_LITE).
 */
#include "cs_leo.h"
#include <stdio.h>
#include <string.h>

/* Caller-owned 64-byte aligned static SRAM buffer (0 B Heap) */
#if defined(CS_LEO_BUILD_LITE)
static uint8_t g_leo_workspace[49152] __attribute__((aligned(64))); /* >= 48,256 B */
#else
static uint8_t g_leo_workspace[147456] __attribute__((aligned(64))); /* >= 139,712 B */
#endif

int main(void) {
    printf("CoreScalar LEO RTOD ABI: 0x%06X\n", cs_leo_get_abi_version());

    cs_leo_config_t cfg;
#if defined(CS_LEO_BUILD_LITE)
    cs_leo_default_config(CS_LEO_MODE_RTOD_GRAPHIC, CS_LEO_EPHEM_BRDC, &cfg);
#else
    cs_leo_default_config(CS_LEO_MODE_RTOD_IF, CS_LEO_EPHEM_PRECISE, &cfg);
#endif

    const size_t req_bytes = cs_leo_workspace_size(&cfg);
    printf("Required static workspace: %zu bytes (%.2f KB)\n",
           req_bytes, (double)req_bytes / 1024.0);
    if (req_bytes > sizeof(g_leo_workspace)) {
        fprintf(stderr, "Static workspace buffer too small.\n");
        return 1;
    }

    /* Optional serialized evaluation/production license token */
    const cs_leo_license_blob_t *license_opt = NULL;
    cs_leo_ctx_t *ctx = NULL;
    cs_leo_status_t st = cs_leo_init(g_leo_workspace, sizeof(g_leo_workspace),
                                     &cfg, license_opt, &ctx);
    if (st != CS_LEO_OK) {
        fprintf(stderr, "cs_leo_init failed: %d\n", (int)st);
        return 1;
    }

    /* Populate per-epoch GNSS measurements from onboard receiver driver */
    cs_leo_sat_obs_t sats[12];
    memset(sats, 0, sizeof(sats));

    cs_leo_epoch_input_t inp;
    memset(&inp, 0, sizeof(inp));
    inp.gps_week        = 2268u;
    inp.gps_tow_s       = 432000.0;
    inp.num_sats        = 0u; /* Populate from GNSS receiver stream */
    inp.tai_minus_utc_s = 37.0;
    inp.f107_flux       = 150.0;
    inp.sats            = sats;

    cs_leo_solution_t sol;
    st = cs_leo_step_epoch(ctx, &inp, &sol);
    printf("Epoch step status: %d (status=%d, heap_alloc=0 B)\n", (int)st, (int)sol.status);

    cs_leo_diagnostics_t diag;
    if (cs_leo_get_diagnostics(ctx, &diag) == CS_LEO_OK) {
        printf("Workspace used: %zu B | Heap bytes: %llu\n",
               diag.workspace_bytes_used, (unsigned long long)diag.heap_alloc_bytes);
    }
    return 0;
}
