#ifndef MIPS_TYPES_H
#define MIPS_TYPES_H

#include <stdint.h>

#define MEM_SIZE  1024
#define NUM_REGS  32
#define TRACE_CAP 65536

typedef enum {
    OP_ADD=0,  OP_ADDI=1,  OP_SUB=2,   OP_SUBI=3,
    OP_MUL=4,  OP_MULI=5,  OP_OR=6,    OP_ORI=7,
    OP_AND=8,  OP_ANDI=9,  OP_XOR=10,  OP_XORI=11,
    OP_LDW=12, OP_STW=13,  OP_BZ=14,   OP_BEQ=15,
    OP_JR=16,  OP_HALT=17, OP_NOP=63
} Opcode;

typedef enum { RTYPE, ITYPE } InstrType;

/* pipeline stage indices: pipe[0]=WB ... pipe[4]=IF */
typedef enum { WB=0, MEM_S=1, EX_S=2, ID_S=3, IF_S=4 } Stage;

typedef struct {
    Opcode    opcode;
    InstrType itype;
    int       rs, rt, rd;
    int32_t   imm;
    int       is_nop;
} Instr;

typedef struct {
    Instr instr;
    int   branch_taken;
} TraceEntry;

typedef struct {
    int     total, arith, logic, mem_i, ctrl;
    int     final_pc;
    int32_t regs[NUM_REGS];
    int     reg_written[NUM_REGS];
    int     n_changed;
    int     changed_addr[MEM_SIZE];
    int32_t changed_val[MEM_SIZE];
} FuncResult;

typedef struct {
    int forwarding;
    int total_cycles;
    int data_stall_cycles;
    int data_hazard_events;
    int branch_events;
    int flush_cycles;
} TimingResult;

#endif /* MIPS_TYPES_H */
