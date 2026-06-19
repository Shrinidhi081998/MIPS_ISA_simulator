#ifndef MIPS_TIMING_SIM_H
#define MIPS_TIMING_SIM_H

#include "mips_types.h"

/* forwarding = 0: no pipeline forwarding
   forwarding = 1: with pipeline forwarding */
TimingResult run_timing(const TraceEntry *trace, int n, int forwarding);

#endif /* MIPS_TIMING_SIM_H */
