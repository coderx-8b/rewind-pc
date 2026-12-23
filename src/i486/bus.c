#include "i486/bus.h"
#include "i486/cpu.h"
#include "i486/mmu.h"

// TODO complete all types of fetching from memeory first [] (urgent)

bool init_bus(Bus *bus) {
  if (bus == nullptr || bus->mem == nullptr || bus->cpu == nullptr)
    return false;

  bus->a20_gate = true;

  return true;
}

uint8_t get_byte(Bus *bus, uint32_t addr) {
    if (PE(bus->cpu->cr0) == 0) {
        return mem_get_byte(bus->mem, gen_rm_op_addr(bus, addr));
    } else if (PE(bus->cpu->cr0) == 1 && VM(bus->cpu->eflags) == 0) {

    }
    return 0x0;
}

uint16_t get_word(Bus *bus, uint32_t addr) {
    return 0x0;
}


// NOTE: instruction fetch default to CS segment selector

// TODO: Exceptions, see when to generate exceptions
uint8_t fetch_inst_byte(Bus *bus) {

  if (PE(bus->cpu->cr0) == 0) {
    // processor in real mode
    return mem_get_byte(bus->mem, gen_rm_addr(bus));
  } else if (PE(bus->cpu->cr0) == 1 && VM(bus->cpu->eflags) == 0){
    // in protected mode
    return mem_get_byte(bus->mem, gen_pm_addr(bus));
  } 
  return 0xFF;
}
