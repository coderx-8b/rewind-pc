#ifndef _REWIND_i486_BUS_H
#define _REWIND_i486_BUS_H

#include "cpu.h"
#include "memory.h"
#include <stdint.h>

typedef struct Bus {
  Cpu *cpu;
  Memory *mem;
  bool a20_gate; // a20 gate controls address wrap arround for real mode
  uint8_t operand_size;
  uint8_t address_size;
  SegmentReg *seg_to_use;

} Bus;

bool init_bus(Bus *bus);

uint8_t *get_byte_addr(Bus *bus);
uint8_t get_byte(Bus *bus, uint32_t addr);
uint16_t get_word(Bus *bus, uint32_t addr);
uint32_t get_dword(Bus *bus, uint32_t addr);
uint8_t fetch_inst_byte(Bus *bus);

#endif
