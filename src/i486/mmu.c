#include <i486/mmu.h>
#include <i486/cpu.h>
#include <i486/exceptions.h>

#define Segment_Present(attr)   ((attr >> 15) & 1)
#define Descriptor_Privilege_Level(attr)    ((attr>>13) & 3)
#define Descriptor_Type(attr)   ((attr >> 12) & 1)
#define Segment_Access_Type(attr)   ((attr >> 8) & 0xF)
#define Default_Operation_Size(attr)    ((attr >> 6) & 1)
#define Granularity(attr)   ((attr >> 7) & 1)
#define Available(attr)   ((attr > 4) & 1)
#define IP(reg) GET_LOW_WORD(reg)

static void inline apply_a20_gate(bool a20_gate, uint32_t *addr) {
    if (!a20_gate) {
        *addr = (*addr) & (uint32_t)(~0x00010000);
    }
}



// This function genereate real mode address 
uint32_t gen_rm_addr(Bus *bus){

    uint32_t addr = 0;
    const Cpu *cpu = bus->cpu;

    if (cpu->eip > cpu->cs.limit) {
      // TODO: generate General protection exception (do again after basics are
      // implemented)
      generate_gp(bus); // TODO: temprory impl
    }
    // On very first instructions after reset the defualt cs_base is used until cs is loaded and cs_base = cs<<4
    addr = cpu->cs.base_addr + cpu->eip;
    apply_a20_gate(bus->a20_gate, &addr);
    return addr;
}

// This function generate protected mode address

uint32_t gen_pm_addr(Bus *bus) {

    uint32_t addr = 0;
    const Cpu *cpu = bus->cpu;

    // TODO: Do limit check correctly
    // TODO: Account for paging and Access and privilege rights


    addr = cpu->cs.base_addr;
    if (Default_Operation_Size(cpu->cs.attrs)) {
        addr += cpu->eip;
    } else {
        addr += IP(cpu->eip);
    }

    apply_a20_gate(bus->a20_gate, &addr);
    return addr;
}
