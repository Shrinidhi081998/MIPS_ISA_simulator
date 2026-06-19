#include "mips_timing_sim.h"
#include "mips_decode.h"
#include <string.h>

/*
 * Pipeline array layout: pipe[WB=0, MEM_S=1, EX_S=2, ID_S=3, IF_S=4]
 * Each slot holds a trace index, or -1 for an empty (NOP) slot.
 *
 * Per-cycle order:
 *   Step 1: Check if HALT has reached WB → stop after counting this cycle.
 *   Step 2: If EX holds a taken branch/JR → flush IF and ID (2 wasted cycles).
 *           Done before hazard check so wrong-path ID slot is never stalled.
 *   Step 3: If ID holds a valid instruction and no stall is pending → check RAW hazards.
 *   Step 4: Advance the pipeline (stall path or normal path).
 *   Step 5: Increment clock; exit if HALT was in WB.
 *
 * No-forwarding stall rules (consumer in ID, producer in):
 *   EX  → 2 stall cycles
 *   MEM → 1 stall cycle
 *   WB  → 0 stalls (write-first / read-second same-cycle rule)
 *
 * With-forwarding stall rules:
 *   Only load-use hazard (LDW in EX, dependent consumer in ID) → 1 stall cycle.
 */
TimingResult run_timing(const TraceEntry *trace, int N, int forwarding)
{
    TimingResult res;
    memset(&res, 0, sizeof(res));
    res.forwarding = forwarding;
    if (N == 0) return res;

    int pipe[5]     = {-1, -1, -1, -1, -1};
    int halt_idx    = N - 1;
    int fetch_idx   = 0;
    int stall_remain = 0;
    int clk          = 0;

    pipe[IF_S] = fetch_idx++;   /* pre-fetch first instruction */

    while (1) {
        /* Step 1 */
        int halt_in_wb = (pipe[WB] == halt_idx);

        /* Step 2: branch flush */
        int flushed_id = 0;
        if (!halt_in_wb && pipe[EX_S] >= 0 && trace[pipe[EX_S]].branch_taken) {
            pipe[IF_S]  = -1;
            pipe[ID_S]  = -1;
            flushed_id  = 1;
            res.branch_events++;
            res.flush_cycles += 2;
            fetch_idx = pipe[EX_S] + 1;   /* redirect to correct execution path */
        }

        /* Step 3: RAW hazard detection */
        int stalls_now = 0;
        if (!halt_in_wb && !flushed_id && pipe[ID_S] >= 0 && stall_remain == 0) {
            const Instr *consumer = &trace[pipe[ID_S]].instr;

            if (pipe[EX_S] >= 0) {
                const Instr *prod = &trace[pipe[EX_S]].instr;
                int dst = dest_reg(prod);
                if (dst > 0 && uses_reg(consumer, dst)) {
                    if (!forwarding)
                        stalls_now = 2;
                    else if (prod->opcode == OP_LDW)
                        stalls_now = 1;   /* load-use: only unresolvable hazard with forwarding */
                }
            }

            if (stalls_now == 0 && pipe[MEM_S] >= 0) {
                const Instr *prod = &trace[pipe[MEM_S]].instr;
                int dst = dest_reg(prod);
                if (dst > 0 && uses_reg(consumer, dst) && !forwarding)
                    stalls_now = 1;
            }

            if (stalls_now > 0) {
                res.data_stall_cycles  += stalls_now;
                res.data_hazard_events++;
                stall_remain = stalls_now;
            }
        }

        /* Step 4: advance pipeline */
        if (!halt_in_wb) {
            if (stall_remain > 0) {
                /* Stall: advance only MEM and WB; insert NOP into EX; freeze ID and IF */
                pipe[WB]    = pipe[MEM_S];
                pipe[MEM_S] = pipe[EX_S];
                pipe[EX_S]  = -1;
                stall_remain--;
            } else {
                /* Normal: shift all stages forward, fetch next instruction */
                pipe[WB]    = pipe[MEM_S];
                pipe[MEM_S] = pipe[EX_S];
                pipe[EX_S]  = pipe[ID_S];
                pipe[ID_S]  = pipe[IF_S];
                pipe[IF_S]  = (fetch_idx < N) ? fetch_idx++ : -1;
            }
        }

        /* Step 5 */
        clk++;
        if (halt_in_wb) break;
    }

    res.total_cycles = clk;
    return res;
}
