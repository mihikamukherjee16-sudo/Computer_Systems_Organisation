#include "logic.h"
#include <stdio.h>

info_t __riscv__add__(info_t info);
info_t __riscv__sub__(info_t info);
info_t __riscv__and__(info_t info);
info_t __riscv__slt__(info_t info);
info_t __riscv__sll__(info_t info);
info_t __riscv__sra__(info_t info);

// I-type arithmetic
info_t __riscv__addi__(info_t info);
info_t __riscv__andi__(info_t info);
info_t __riscv__ori__(info_t info);
info_t __riscv__xori__(info_t info);

// I-type loads
info_t __riscv__ld__(info_t info);
info_t __riscv__lw__(info_t info);
info_t __riscv__lb__(info_t info);

// S-type
info_t __riscv__sd__(info_t info);
info_t __riscv__sw__(info_t info);
info_t __riscv__sb__(info_t info);

// U-type
info_t __riscv__lui__(info_t info);

// B-type
info_t __riscv__beq__(info_t info);
//helper declarations 
uint64_t get_imm(uint32_t inst);
uint32_t get_inst_t(uint32_t inst);
uint64_t get_rd(uint32_t inst);
uint64_t get_rs1(uint32_t inst);
uint64_t get_rs2(uint32_t inst);


uint32_t fetch(uint64_t PC, uint32_t *instructions) {
    return instructions[PC/4];

}


info_t decode(uint32_t inst) {
    info_t decoded_inst;
    decoded_inst.rd = get_rd(inst);
    decoded_inst.rs1 = (get_rs1(inst) == 0)? 0: registers[get_rs1(inst)];
    decoded_inst.rs2 = (get_rs2(inst)== 0) ? 0: registers[get_rs2(inst)];
    decoded_inst.imm = get_imm(inst);
    decoded_inst.res = 0;
    decoded_inst.inst = get_inst_t(inst);
    // S and B types 
    if (decoded_inst.inst == SD || decoded_inst.inst == SW || decoded_inst.inst == SB || decoded_inst.inst == BEQ){
        decoded_inst.rd = 0;
    }
    return decoded_inst;
}



info_t execute(info_t info) {
    switch(info.inst){
        case ADD:  
        info = __riscv__add__(info);  
        break;
        case SUB:  
        info = __riscv__sub__(info);  
        break;
        case AND:  
        info = __riscv__and__(info);  
        break;
        case SLT:  
        info = __riscv__slt__(info);  
        break;
        case SLL:  
        info = __riscv__sll__(info);  
        break;
        case SRA:  
        info = __riscv__sra__(info);  
        break;
        case ADDI: 
        info = __riscv__addi__(info); 
        break;
        case ANDI: 
        info = __riscv__andi__(info); 
        break;
        case ORI:  
        info = __riscv__ori__(info);  
        break;
        case XORI: 
        info = __riscv__xori__(info); 
        break;
        case LUI:  
        info = __riscv__lui__(info);  
        break;
        case BEQ:  
        info = __riscv__beq__(info);  
        break;
       
        case LB: case LW: case LD:
        case SB: case SW: case SD:
            info.res = info.rs1 + info.imm;
            break;
        default:
            info.res = 0;
    }
    return info;

}

info_t memory(info_t info) {
    switch (info.inst){
        case LD: 
        info = __riscv__ld__(info); 
        break;
        case LW: 
        info = __riscv__lw__(info); 
        break;
        case LB: 
        info = __riscv__lb__(info); 
        break;
        case SD: 
        info = __riscv__sd__(info); 
        break;
        case SW: 
        info = __riscv__sw__(info); 
        break;
        case SB: 
        info = __riscv__sb__(info); 
        break;
        default: 
        break;
    }
    return info;
}


uint64_t writeback(uint64_t PC, info_t info) {
    if (info.rd != 0){
        registers[info.rd] = info.res;
    }
    if (info.inst == BEQ && info.res == 1){
        return PC + info.imm; //BEQ requires offset by imm ( start + imm )
    }
    PC += 4;
    return PC;

}

//Per Instruction Functions:
// R-type
info_t __riscv__add__(info_t info){
    info.res = info.rs1 + info.rs2;
    return info;
}
info_t __riscv__sub__(info_t info){
    info.res = info.rs1 - info.rs2;
    return info;
}
info_t __riscv__and__(info_t info){
    info.res = info.rs1 & info.rs2;
    return info;
}
info_t __riscv__slt__(info_t info){
    info.res = ((int64_t)info.rs1 < (int64_t)info.rs2);
    return info;
}
info_t __riscv__sll__(info_t info){
    info.res = info.rs1 << (info.rs2 & 0x0000003f);
    return info;
}
info_t __riscv__sra__(info_t info){
    info.res = (uint64_t)((int64_t)info.rs1 >> (info.rs2 & 0x0000003f));
    return info;
}

// I-type arithmetic
info_t __riscv__addi__(info_t info){
    info.res = info.imm + info.rs1;
    return info;
}
info_t __riscv__andi__(info_t info){
    info.res = info.imm & info.rs1;
    return info;
}
info_t __riscv__ori__(info_t info){
    info.res = info.imm | info.rs1;
    return info;
}
info_t __riscv__xori__(info_t info){
    info.res = info.imm ^ info.rs1;
    return info;
}

// U-type / B-type 
info_t __riscv__lui__(info_t info){
    info.res = info.imm;
    return info;
}
info_t __riscv__beq__(info_t info){
    info.res = (info.rs1 == info.rs2); // 1 = taken
    return info;
}

// loads 
info_t __riscv__ld__(info_t info){
    uint64_t address = info.res;
    uint64_t val = 0;
    for (int i = 0; i < 8; i++){
        val |= (uint64_t)ht_get(data, address + i) << (8*i); // little endian
    }
    info.res = val;
    return info;
}
info_t __riscv__lw__(info_t info){
    uint64_t address = info.res;
    uint32_t val = 0;
    for (int k = 0; k < 4; k++){
        val |= (uint32_t)ht_get(data, address + k) << (8*k);
    }
    info.res = (uint64_t)(int64_t)(int32_t)val; 
    return info;
}
info_t __riscv__lb__(info_t info){
    uint64_t address = info.res;
    uint8_t val = ht_get(data, address);
    info.res = (uint64_t)(int64_t)(int8_t)val; 
    return info;
}

//stores 
info_t __riscv__sd__(info_t info){
    uint64_t address = info.res;
    for (int k = 0; k < 8; k++){
        ht_insert(data, address + k, (uint8_t)(info.rs2 >> (8*k)));
    }
    return info;
}
info_t __riscv__sw__(info_t info){
    uint64_t address = info.res;
    for (int k = 0; k < 4; k++){
        ht_insert(data, address + k, (uint8_t)(info.rs2 >> (8*k)));
    }
    return info;
}
info_t __riscv__sb__(info_t info){
    uint64_t address = info.res;
    ht_insert(data, address, (uint8_t)info.rs2);
    return info;
}
//helper methods
uint64_t get_imm(uint32_t inst){
    uint32_t opcode_mask = 0x0000007f;
    uint32_t opcode = opcode_mask & inst;
    uint64_t imm = 0;
    //I-type - Arithmetic and Load
    if (opcode == 0x03 || opcode == 0x13){
        uint32_t mask = 0xfff00000;
        imm = (mask & inst)>>20; //zero extended
        if (imm & 0x800){ //if imm is negative 
        imm |= 0xfffff000; 
        }
    }
    //S-type
    else if (opcode == 0x23){
        uint32_t lower_mask = 0b11111 << 7;
        uint32_t upper_mask = 0b1111111u << 25;
        imm = ((inst & lower_mask) >> 7) | ((inst & upper_mask) >> 20);
        if (imm & 0x800){
            imm |= 0xfffff000;
        }
    }
    //U-Type
    else if (opcode == 0x37){
        uint32_t mask = 0xfffff000;
        imm = (inst & mask);
    }
    // B-type
    else if (opcode == 0x63){
        imm = ((inst & 0x80000000) >> 19) | ((inst & 0x00000080) << 4) | ((inst & (0b111111 << 25)) >> 20) | ((inst & (0b1111 << 8)) >> 7);
        if (imm & 0x1000){
        imm |= 0xffffe000;
    }
    }
    return (uint64_t)(int64_t)(int32_t)imm; //sign.extend to 64 bits
}

uint32_t get_inst_t(uint32_t inst){
    uint32_t opcode_mask = 0x0000007f;
    uint32_t opcode = opcode_mask & inst;
    uint32_t func3_mask = 0b111 << 12;
    uint64_t func3 = (func3_mask & inst) >> 12;
    uint64_t func7 = (inst & (0b1111111u << 25)) >> 25;
    //I-type Load
    if (opcode == 0x03){
        if (func3 == 0x0){return LB;};
        if (func3 == 0x2){return LW;};
        if (func3 == 0x3) {return LD;};
    }
    //I type Arithmetic
    if (opcode == 0x13){
        if (func3 == 0x0){return ADDI;};
        if (func3 == 0x7){return ANDI;};
        if (func3 == 0x6){return ORI;};
        if (func3 == 0x4){return XORI;};
    }
    //R-type
    if (opcode == 0x33){
        if (func3 == 0x0){
            if (func7 == 0x00){return ADD; };
            if (func7 == 0x20){return SUB;};
        }
        if (func3 == 0x7){
            if (func7 == 0x00){return AND;};
        }
        if (func3 == 0x1){
            if (func7 == 0x00){return SLL; };
        }
        if (func3 == 0x5){
            if (func7 == 0x20){return SRA;};
        }
        if (func3 == 0x2){
            if (func7 == 0x00){return SLT;};
        }
    }
    // S-Type
    if (opcode == 0x23){
        if (func3 == 0x0){return SB;};
        if (func3 == 0x2){return SW;};
        if (func3 == 0x3){return SD;};
    }
    else if (opcode == 0x37) return LUI;
    else if (opcode == 0x63) return BEQ;
    return 0;
}



uint64_t get_rd(uint32_t inst){
    uint32_t mask = 0b11111 << 7;
    uint64_t rd = (mask & inst) >> 7;
    return rd;
}

uint64_t get_rs1(uint32_t inst){
    uint32_t mask = 0b11111 << 15;
    uint64_t rs1 = (mask & inst) >> 15;
    return rs1;
}

uint64_t get_rs2(uint32_t inst){
    uint32_t mask = 0b11111 << 20;
    uint64_t rs2 = (mask & inst) >> 20;
    return rs2;
}



