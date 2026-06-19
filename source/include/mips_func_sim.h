#ifndef MIPS_FUNC_SIM_H
#define MIPS_FUNC_SIM_H

#include "mips_types.h"

FuncResult   run_functional(void);
TraceEntry  *build_trace(int *out_n);

#endif /* MIPS_FUNC_SIM_H */
