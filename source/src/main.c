#include <stdio.h>
#include <stdlib.h>

#include "mips_decode.h"
#include "mips_func_sim.h"
#include "mips_timing_sim.h"
#include "mips_output.h"

int main(int argc, char *argv[])
{
    const char *filename = (argc >= 2) ? argv[1] : "input.txt";
    if (!load_memory(filename)) return 1;

    /* A) Functional simulation */
    FuncResult fr = run_functional();
    print_functional(&fr);

    /* Build dynamic execution trace (shared by both timing simulators) */
    int trace_n = 0;
    TraceEntry *trace = build_trace(&trace_n);

    /* B) Timing simulation — no pipeline forwarding */
    TimingResult tnf = run_timing(trace, trace_n, 0);
    print_timing(&tnf);

    /* C) Timing simulation — with pipeline forwarding */
    TimingResult tf = run_timing(trace, trace_n, 1);
    print_timing(&tf);

    /* Speedup */
    printf("========================================\n");
    printf(" SPEEDUP ANALYSIS\n");
    printf("========================================\n\n");
    printf("  Cycles without forwarding:           %d\n", tnf.total_cycles);
    printf("  Cycles with forwarding:              %d\n", tf.total_cycles);
    if (tf.total_cycles > 0) {
        double speedup = (double)tnf.total_cycles / tf.total_cycles;
        printf("  Speedup (no-fwd / fwd):              %.4f\n", speedup);
    }
    printf("\n");

    free(trace);
    return 0;
}
