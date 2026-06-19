#include "mips_decode.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

uint32_t mem_image[MEM_SIZE];
int      mem_words = 0;

int load_memory(const char *filename)
{
    FILE *f = fopen(filename, "r");
    if (!f) { fprintf(stderr, "Error: cannot open '%s'\n", filename); return 0; }
    char line[32];
    mem_words = 0;
    while (fgets(line, sizeof(line), f) && mem_words < MEM_SIZE) {
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') continue;
        mem_image[mem_words++] = (uint32_t)strtoul(line, NULL, 16);
    }
    fclose(f);
    return mem_words > 0;
}

static int is_rtype_op(int op)
{
    return op == OP_ADD || op == OP_SUB || op == OP_MUL
        || op == OP_OR  || op == OP_AND || op == OP_XOR;
}

Instr decode(uint32_t word)
{
    Instr i;
    int op  = (word >> 26) & 0x3F;
    int rs  = (word >> 21) & 0x1F;
    int rt  = (word >> 16) & 0x1F;
    int rd    = (word >> 11) & 0x1F;
    int rtype = is_rtype_op(op);
    int imm   = 0;
    if (!rtype) { imm = (int)(word & 0xFFFF); if (imm & 0x8000) imm -= 0x10000; }

    i.opcode = (Opcode)op;
    i.rs     = rs;
    i.rt     = rt;
    i.rd     = rd;
    i.imm    = imm;
    i.itype  = rtype ? RTYPE : ITYPE;
    i.is_nop = (op == OP_NOP);
    return i;
}

/* Returns the destination register index written by instr, or -1 if none. */
int dest_reg(const Instr *instr)
{
    if (instr->is_nop) return -1;
    switch (instr->opcode) {
        case OP_HALT: case OP_STW: case OP_BZ: case OP_BEQ: case OP_JR:
            return -1;
        default:
            break;
    }
    return (instr->itype == RTYPE) ? instr->rd : instr->rt;
}

/* Returns 1 if consumer reads register reg, else 0. */
int uses_reg(const Instr *consumer, int reg)
{
    if (reg <= 0 || consumer->is_nop) return 0;
    switch (consumer->opcode) {
        case OP_NOP: case OP_HALT:
            return 0;
        case OP_JR: case OP_BZ:
            return consumer->rs == reg;
        case OP_STW: case OP_BEQ:
            return (consumer->rs == reg) || (consumer->rt == reg);
        default:
            if (consumer->itype == RTYPE)
                return (consumer->rs == reg) || (consumer->rt == reg);
            return consumer->rs == reg;
    }
}

/* Executes one instruction: updates regs[] and mem[], sets *next_PC.
   Returns 1 if a branch/jump was taken, 0 otherwise. */
int exec_instr(const Instr *instr, int32_t regs[], uint32_t mem[],
               int PC, int *next_PC)
{
    int taken = 0;
    *next_PC  = PC + 1;
    regs[0]   = 0;

    switch (instr->opcode) {
        case OP_ADD:  regs[instr->rd] = regs[instr->rs] + regs[instr->rt]; break;
        case OP_ADDI: regs[instr->rt] = regs[instr->rs] + instr->imm;      break;
        case OP_SUB:  regs[instr->rd] = regs[instr->rs] - regs[instr->rt]; break;
        case OP_SUBI: regs[instr->rt] = regs[instr->rs] - instr->imm;      break;
        case OP_MUL:  regs[instr->rd] = regs[instr->rs] * regs[instr->rt]; break;
        case OP_MULI: regs[instr->rt] = regs[instr->rs] * instr->imm;      break;
        case OP_OR:   regs[instr->rd] = regs[instr->rs] | regs[instr->rt]; break;
        case OP_ORI:  regs[instr->rt] = regs[instr->rs] | instr->imm;      break;
        case OP_AND:  regs[instr->rd] = regs[instr->rs] & regs[instr->rt]; break;
        case OP_ANDI: regs[instr->rt] = regs[instr->rs] & instr->imm;      break;
        case OP_XOR:  regs[instr->rd] = regs[instr->rs] ^ regs[instr->rt]; break;
        case OP_XORI: regs[instr->rt] = regs[instr->rs] ^ instr->imm;      break;
        case OP_LDW: {
            int addr = regs[instr->rs] + instr->imm, widx = addr / 4;
            if (widx >= 0 && widx < MEM_SIZE)
                regs[instr->rt] = (int32_t)mem[widx];
            break;
        }
        case OP_STW: {
            int addr = regs[instr->rs] + instr->imm, widx = addr / 4;
            if (widx >= 0 && widx < MEM_SIZE)
                mem[widx] = (uint32_t)regs[instr->rt];
            break;
        }
        case OP_BZ:
            if (regs[instr->rs] == 0) { *next_PC = PC + instr->imm; taken = 1; }
            break;
        case OP_BEQ:
            if (regs[instr->rs] == regs[instr->rt]) { *next_PC = PC + instr->imm; taken = 1; }
            break;
        case OP_JR:
            *next_PC = regs[instr->rs] / 4; taken = 1;
            break;
        default:
            break;
    }

    regs[0] = 0;   /* R0 is hardwired to 0 */
    return taken;
}
