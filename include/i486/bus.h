#ifndef _REWIND_i486_BUS_H
#define _REWIND_i486_BUS_H

#include <stdint.h>
#include "cpu.h"
#include "memory.h"



typedef struct Bus {
    Cpu *cpu;
    Memory *mem;
    bool a20_gate;  // a20 gate controls address wrap arround for real mode
    uint8_t exception_mark; // if zero no exception to generate

} Bus;

bool init_bus(Bus *bus);

uint8_t fetch_inst_byte(Bus *bus);

#endif
