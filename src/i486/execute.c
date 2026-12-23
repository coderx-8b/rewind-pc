#include "i486/bus.h"
#include "i486/instructions.h"
#include <i486/cpu.h>
#include <stdint.h>


static inline void add_Eb_Gb(Cpu *cpu, InstructionInfo *inst_info) {
    inst_info->operand_size = OPERAND8;
}

static inline void set_default_op_size(Cpu *cpu, InstructionInfo *inst_info) {

  if (cpu->mode == REAL_MODE) {
    inst_info->operand_size = OPERAND16;
    if (cpu->prefix_override & OPERAND_SIZE_PREFIX) {
      inst_info->operand_size = OPERAND32;
    }
    inst_info->address_size = ADDRESS16;
    if (cpu->prefix_override & ADDRESS_SIZE_PREFIX) {
      inst_info->address_size = ADDRESS32;
    }
  } else if (cpu->mode == PROTECTED_MODE) {
    inst_info->address_size = CS_ATTR_D(cpu->cs.attrs);
    inst_info->operand_size = inst_info->address_size;
    if (cpu->prefix_override & OPERAND_SIZE_PREFIX) {
      inst_info->operand_size = OPERAND16;
    }
    if (cpu->prefix_override & ADDRESS_SIZE_PREFIX) {
      inst_info->address_size = ADDRESS16;
    }
  }
}

void execute_inst(Cpu *cpu) {

  uint8_t op = fetch_inst_byte(cpu->bus);

  // TODO: check for exception mark

  InstructionInfo inst_info;
  InstructionName inst = decode(cpu, op, &inst_info);
  set_default_op_size(cpu, &inst_info);

  switch (inst) {

  case ADD_Eb_Gb:
    add_Eb_Gb(cpu, &inst_info);
    break;
  }
}
