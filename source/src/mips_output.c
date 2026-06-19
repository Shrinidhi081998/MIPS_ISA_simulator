#include "mips_output.h"
#include <stdio.h>

void print_functional(const FuncResult *r)
{
    int i;
    printf("========================================\n");
    printf(" FUNCTIONAL SIMULATOR OUTPUT\n");
    printf("========================================\n\n");

    printf("Instruction counts:\n\n");
    printf("  Total number of instructions:        %d\n", r->total);
    printf("  Arithmetic instructions:             %d\n", r->arith);
    printf("  Logical instructions:                %d\n", r->logic);
    printf("  Memory access instructions:          %d\n", r->mem_i);
    printf("  Control transfer instructions:       %d\n", r->ctrl);

    printf("\nFinal register state:\n\n");
    printf("  Program counter: %d\n", r->final_pc);
    for (i = 1; i < NUM_REGS; i++)
        if (r->reg_written[i])
            printf("  R%d : %d\n", i, r->regs[i]);

    printf("\nFinal memory state (changed locations only):\n\n");
    if (r->n_changed == 0) {
        printf("  (no changes)\n");
    } else {
        for (i = 0; i < r->n_changed; i++)
            printf("  Address: %d, Contents: %d\n",
                   r->changed_addr[i], r->changed_val[i]);
    }
    printf("\n");
}

void print_timing(const TimingResult *t)
{
    printf("========================================\n");
    if (t->forwarding)
        printf(" TIMING SIMULATOR (WITH FORWARDING)\n");
    else
        printf(" TIMING SIMULATOR (NO FORWARDING)\n");
    printf("========================================\n\n");

    printf("  Data hazard stall cycles:            %d\n", t->data_stall_cycles);
    printf("  Data hazard events:                  %d\n", t->data_hazard_events);
    if (t->data_hazard_events > 0) {
        double avg = (double)t->data_stall_cycles / t->data_hazard_events;
        printf("  Avg stall penalty per hazard:        %.2f\n", avg);
    }
    if (t->forwarding)
        printf("  Hazards NOT eliminated (load-use):   %d\n", t->data_hazard_events);
    printf("  Taken branch/JR flushes:             %d\n", t->branch_events);
    printf("  Flush cycles (2 per flush):          %d\n", t->flush_cycles);
    printf("  Total stall+flush cycles:            %d\n",
           t->data_stall_cycles + t->flush_cycles);
    printf("\n  Total number of clock cycles:        %d\n", t->total_cycles);
    printf("\n  Program Halted\n\n");
}
