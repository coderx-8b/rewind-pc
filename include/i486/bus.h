#ifndef _REWIND_i486_BUS_H
#define _REWIND_i486_BUS_H

#include <stdint.h>
#include "cpu.h"
#include "memory.h"




typedef struct Bus {
    Cpu *cpu;
    Memory *mem;
    bool a20_gate;  // a20 gate controls address wrap arround for real mode

} Bus;

bool init_bus(Bus *bus);


uint8_t* get_byte_addr(Bus *bus);
uint8_t get_byte(Bus *bus, uint32_t addr);
uint16_t get_word(Bus *bus, uint32_t addr);
uint32_t get_dword(Bus *bus, uint32_t addr);
uint8_t fetch_inst_byte(Bus *bus);

#endif
