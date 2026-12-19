#include "i486/bus.h"
#include "i486/instructions.h"
#include <i486/cpu.h>
#include <stdint.h>

void resolve_mod_16(Cpu* cpu, InstructionInfo *inst_info) {
  int mod = (inst_info->mod_rm >> 6) & 3;
  int rm = inst_info->mod_rm & 7;
  uint32_t addr;
  switch (rm) {
  case 0:
    if (mod == 0) {
        addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi);

    } else if (mod == 1) {

    } else {
    }
    break;
  case 1:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  case 2:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  case 3:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;

  case 4:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  case 5:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  case 6:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  case 7:

    if (mod == 0) {

    } else if (mod == 1) {

    } else {
    }
    break;
  }

  // register mode is handled by instructions
}

static inline void add_Eb_Gb(Cpu *cpu, InstructionInfo *inst_info) {}

static inline void set_default_op_size(Cpu *cpu, InstructionInfo *inst_info) {

  if (cpu->mode == REAL_MODE) {
    inst_info->address_size = false;
    inst_info->operand_size = false;
    if (cpu->prefix_override & OPERAND_SIZE_PREFIX) {
      inst_info->operand_size = true;
    }
    if (cpu->prefix_override & ADDRESS_SIZE_PREFIX) {
      inst_info->address_size = true;
    }
  } else if (cpu->mode == PROTECTED_MODE) {
    inst_info->address_size = CS_ATTR_D(cpu->cs.attrs);
    inst_info->operand_size = inst_info->address_size;
    if (cpu->prefix_override & OPERAND_SIZE_PREFIX) {
      inst_info->operand_size = false;
    }
    if (cpu->prefix_override & ADDRESS_SIZE_PREFIX) {
      inst_info->address_size = false;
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
