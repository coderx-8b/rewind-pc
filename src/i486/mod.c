#include "i486/instructions.h"
#include <i486/cpu.h>
#include <stdint.h>

typedef  void (*mod_func)(Cpu *cpu, InstructionInfo *inst_info);



// NOTE: InstructionInfo must have addressing size and operand size so we can select what functions to call for getting data
void addressing16_00_000(Cpu *cpu, InstructionInfo *inst_info) {
    uint32_t addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi);
}

static mod_func mod16[] = {
    addressing16_00_000
};

void resolve_mod16(Cpu *cpu, InstructionInfo *inst_info){

}
