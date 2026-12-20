#include "i486/bus.h"
#include "i486/instructions.h"
#include <i486/cpu.h>
#include <stdint.h>

static inline void resolveOperands(Cpu *cpu, InstructionInfo *inst_info,
                                   uint32_t addr) {

  if (inst_info->operand_size == OPERAND8) {
    inst_info->op1 = get_byte(cpu->bus, addr);
    if (((inst_info->mod_rm >> 3) & 7) > 3) {
      inst_info->op2 =
          GET_HIGH_BYTE(*registers_byte[(inst_info->mod_rm >> 3) & 7]);
    } else {
      inst_info->op2 =
          GET_LOW_BYTE(*registers_byte[(inst_info->mod_rm >> 3) & 7]);
    }
  } else if (inst_info->operand_size == OPERAND16) {
    inst_info->op1 = get_word(cpu->bus, addr);
    inst_info->op2 =
        GET_LOW_WORD(*registers_d_word[(inst_info->mod_rm >> 3) & 7]);
  } else {
    inst_info->op1 = get_dword(cpu->bus, addr);
    inst_info->op2 = *registers_d_word[(inst_info->mod_rm >> 3) & 7];
  }
}

void resolve_mod16(Cpu *cpu, InstructionInfo *inst_info) {
  int mod_rm =
      ((inst_info->mod_rm >> 3) & 0b00011000) | (inst_info->mod_rm & 7);

  uint32_t addr;
  switch (mod_rm) {
  case 0:
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi);
    break;
  case 1:
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->edi);
    break;
  case 2:
    addr = GET_LOW_WORD(cpu->ebp) + GET_LOW_WORD(cpu->esi);
    break;
  case 3:
    addr = GET_LOW_WORD(cpu->ebp) + GET_LOW_WORD(cpu->edi);
    break;
  case 4:
    addr = GET_LOW_WORD(cpu->esi);
    break;

  case 5:
    addr = GET_LOW_WORD(cpu->edi);
    break;
  case 6:
    // displacement disp16 fetch 2 bytes
    addr = get_word(cpu->bus, cpu->eip);
    break;
  case 7:
    addr = GET_LOW_WORD(cpu->ebx);
    break;

  case 8:

    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi) +
           get_byte(cpu->bus, cpu->eip);
    break;
  case 9:
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->edi) +
           get_byte(cpu->bus, cpu->eip);
    break;
  case 10:

    addr = GET_LOW_WORD(cpu->ebp) + GET_LOW_WORD(cpu->esi) +
           get_byte(cpu->bus, cpu->eip);
    break;
  case 11:

    addr = GET_LOW_WORD(cpu->ebp) + GET_LOW_WORD(cpu->edi) +
           get_byte(cpu->bus, cpu->eip);
    break;
  case 12:
    addr = GET_LOW_WORD(cpu->esi) + get_byte(cpu->bus, cpu->eip);
    break;
  case 13:
    addr = GET_LOW_WORD(cpu->edi) + get_byte(cpu->bus, cpu->eip);
    break;

  case 14:
    addr = GET_LOW_WORD(cpu->ebp) + get_byte(cpu->bus, cpu->eip);
    break;
  case 15:
    addr = GET_LOW_WORD(cpu->ebx) + get_byte(cpu->bus, cpu->eip);
    break;
  case 16:
    
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi) + get_word(cpu->bus, cpu->eip);
    break;
  case 17:

    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->edi) + get_word(cpu->bus, cpu->eip);
    break;
  case 18:
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->esi) + get_word(cpu->bus, cpu->eip);
    break;
  case 19:
    addr = GET_LOW_WORD(cpu->ebx) + GET_LOW_WORD(cpu->edi) + get_word(cpu->bus, cpu->eip);
    break;

  case 20:
    addr = GET_LOW_WORD(cpu->esi) + get_word(cpu->bus, cpu->eip);
    break;
  case 21:
    addr = GET_LOW_WORD(cpu->edi) + get_word(cpu->bus, cpu->eip);
    break;
  case 22:
    addr = GET_LOW_WORD(cpu->ebp) + get_word(cpu->bus, cpu->eip);
    break;
  case 23:
    addr = GET_LOW_WORD(cpu->ebx) + get_word(cpu->bus, cpu->eip);
    break;
  default:
    // error;
  }

  if (mod_rm < 24) {
    resolveOperands(cpu, inst_info, addr);
    return;
  }

  int rm = inst_info->mod_rm & 7;
  int reg = (inst_info->mod_rm >> 3) & 7;
  if (inst_info->operand_size == OPERAND8) {
    if (rm > 3) {
      inst_info->op1 = GET_HIGH_BYTE(*registers_byte[rm]);
    } else {
      inst_info->op1 = GET_LOW_BYTE(*registers_byte[rm]);
    }
    if (reg > 3) {
      inst_info->op2 = GET_HIGH_BYTE(*registers_byte[reg]);
    } else {
      inst_info->op2 = GET_LOW_BYTE(*registers_byte[reg]);
    }
  } else if (inst_info->operand_size == OPERAND16) {
    inst_info->op1 = GET_LOW_WORD(*registers_d_word[rm]);
    inst_info->op2 = GET_LOW_WORD(*registers_d_word[reg]);
  } else {
    inst_info->op1 = *registers_d_word[rm];
    inst_info->op2 = *registers_d_word[reg];
  }
}

static void mod32_sib(Cpu *cpu) {

}

void resolve_mod32(Cpu *cpu, InstructionInfo *inst_info) {

}

