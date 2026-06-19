#ifndef MIPS_DECODE_H
#define MIPS_DECODE_H

#include "mips_types.h"

/* Shared memory image — defined in mips_decode.c, used by all modules */
extern uint32_t mem_image[MEM_SIZE];
extern int      mem_words;

int   load_memory(const char *filename);
Instr decode(uint32_t word);
int   dest_reg(const Instr *instr);
int   uses_reg(const Instr *consumer, int reg);
int   exec_instr(const Instr *instr, int32_t regs[], uint32_t mem[],
                 int PC, int *next_PC);

#endif /* MIPS_DECODE_H */
