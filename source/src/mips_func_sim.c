#include "mips_func_sim.h"
#include "mips_decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ── A) Functional simulator ─────────────────────────────────────────────── */
FuncResult run_functional(void)
{
    FuncResult r;
    memset(&r, 0, sizeof(r));

    int32_t  regs[NUM_REGS];
    uint32_t lmem[MEM_SIZE];
    int i;
    for (i = 0; i < NUM_REGS; i++) regs[i] = 0;
    for (i = 0; i < MEM_SIZE; i++) lmem[i] = mem_image[i];

    int PC = 0;
    while (1) {
        if (PC < 0 || PC >= mem_words) { fprintf(stderr, "PC out of range\n"); break; }
        Instr in = decode(lmem[PC]);

        r.total++;
        switch (in.opcode) {
            case OP_ADD: case OP_ADDI: case OP_SUB: case OP_SUBI:
            case OP_MUL: case OP_MULI:
                r.arith++; break;
            case OP_OR:  case OP_ORI:  case OP_AND: case OP_ANDI:
            case OP_XOR: case OP_XORI:
                r.logic++; break;
            case OP_LDW: case OP_STW:
                r.mem_i++; break;
            default:
                r.ctrl++;  break;
        }

        if (in.opcode == OP_HALT) { PC++; break; }   /* PC advances past HALT */

        int next_PC;
        exec_instr(&in, regs, lmem, PC, &next_PC);
        { int d = dest_reg(&in); if (d > 0) r.reg_written[d] = 1; }
        PC = next_PC;
    }

    r.final_pc = PC * 4;
    for (i = 0; i < NUM_REGS; i++) r.regs[i] = regs[i];

    r.n_changed = 0;
    for (i = 0; i < mem_words; i++) {
        if (lmem[i] != mem_image[i]) {
            r.changed_addr[r.n_changed] = i * 4;
            r.changed_val [r.n_changed] = (int32_t)lmem[i];
            r.n_changed++;
        }
    }
    return r;
}

/* ── Build dynamic execution trace (used by both timing simulators) ──────── */
TraceEntry *build_trace(int *out_n)
{
    TraceEntry *trace = (TraceEntry *)malloc(TRACE_CAP * sizeof(TraceEntry));
    if (!trace) { fprintf(stderr, "Out of memory\n"); exit(1); }

    int32_t  regs[NUM_REGS];
    uint32_t lmem[MEM_SIZE];
    int i, n = 0;
    for (i = 0; i < NUM_REGS; i++) regs[i] = 0;
    for (i = 0; i < MEM_SIZE; i++) lmem[i] = mem_image[i];

    int PC = 0;
    while (1) {
        Instr in = decode(lmem[PC]);
        if (in.opcode == OP_HALT) {
            trace[n].instr        = in;
            trace[n].branch_taken = 0;
            n++;
            break;
        }
        int next_PC;
        int taken = exec_instr(&in, regs, lmem, PC, &next_PC);
        trace[n].instr        = in;
        trace[n].branch_taken = taken;
        n++;
        if (n >= TRACE_CAP) { fprintf(stderr, "Trace capacity exceeded\n"); exit(1); }
        PC = next_PC;
    }
    *out_n = n;
    return trace;
}
