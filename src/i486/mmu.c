#include <i486/mmu.h>
#include <i486/cpu.h>
#include <i486/exceptions.h>
#include <stdint.h>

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



uint32_t gen_rm_op_addr(Bus *bus, uint32_t offset) {
    // NOTE: It assumes for that offset is already & with 0xFFFF (reasearch again)
    const Cpu *cpu = bus->cpu;

    // NOTE: Assumes OPERAND8 to be 1 16 - 2 and 32 - 3
    uint8_t ch = bus->operand_size - 1;
    if ((offset + ch) > bus->seg_to_use->limit) {
        //TODO Generate exception
    }

    uint32_t addr = bus->seg_to_use->base_addr + offset;
    apply_a20_gate(bus->a20_gate, &addr);
    return addr;
    
    
}
// This function genereate real mode address 
uint32_t gen_rm_addr(Bus *bus){

    uint32_t addr = 0;
    const Cpu *cpu = bus->cpu;

    if (cpu->eip > cpu->cs.limit) { // mark as a flag on a instruction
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

// Instruction fetch in protected mode (PE == 1 && VM == 0)
// logical address = cs_base_address + eip
// if g==1 then cs_limit << 12 | 0x00000FFF (4kb to 4gb)
// if eip + instruction length - 1 > cs_limit then generate gp
// generate gp exception
// if not then
// if paging is disabled then logical address is physical address


uint32_t gen_pm_addr(Bus *bus) {

    uint32_t addr = 0;
    const Cpu *cpu = bus->cpu;

    // TODO: Do limit check correctly
    // TODO: Account for paging and Access and privilege rights


    addr = cpu->cs.base_addr;
    if (cpu->eip > cpu->cs.limit) {
        // flag the instruction for gp and when decode generate exception
    }

    addr = cpu->cs.base_addr + cpu->eip;

    apply_a20_gate(bus->a20_gate, &addr);
    return addr;
}
