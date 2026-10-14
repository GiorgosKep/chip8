#include "chip8.h"
#include "ins.h"
#include <stdlib.h>
#include <stdio.h>

void fetch(struct RAM* ram, struct CHIP8* chip8)
{
    uint8_t byte1 = ram->PROGRAM_SPACE[chip8->PC - 0x200];
    uint8_t byte2 = ram->PROGRAM_SPACE[(chip8->PC + 1) - 0x200];
    chip8->opcode = (byte1 << 8) | byte2;
    chip8->PC += 2;
}

void decode(struct CHIP8* chip8)
{
    chip8->nibble = chip8->opcode & 0xF000;
    switch (chip8->nibble)
    {
    case 0x1000:
        chip8->NNN = chip8->opcode & 0x0FFF;
        _1NNN(chip8);
        return;
    case 0x2000:
        chip8->NNN = chip8->opcode & 0x0FFF;
        _2NNN(chip8);
        return;
    case 0x3000:
        chip8->NN = chip8->opcode & 0x00FF;
        //chip8.V2 = NN;
        chip8->X = (chip8->opcode & 0x0F00) >> 8;
        _3XNN(chip8, findAddressReg(chip8, chip8->X + '0'));
        return;
    case 0x4000:
        chip8->NN = chip8->opcode & 0x00FF;
        //chip8.V2 = 65;
        chip8->X = (chip8->opcode & 0x0F00) >> 8;
        _4XNN(chip8, findAddressReg(chip8, chip8->X + '0'));
        return;
    case 0x5000:
        chip8->X = (chip8->opcode & 0x0F00) >> 8;
        chip8->Y = (chip8->opcode & 0x00F0) >> 4;
        _5XY0(chip8, findAddressReg(chip8, chip8->X + '0'), findAddressReg(chip8, chip8->Y + '0'));
        return;
    case 0x6000:
        chip8->NN = chip8->opcode & 0x00FF;
        chip8->X = (chip8->opcode & 0x0F00) >> 8;
        _6XNN(chip8, findAddressReg(chip8, chip8->X + '0'));
        return;
    case 0x7000:
        chip8->NN = chip8->opcode & 0x00FF;
        chip8->X = (chip8->opcode & 0x0F00) >> 8;
        _7XNN(chip8, findAddressReg(chip8, chip8->X + '0'));
        return;
    }
    // Special opcodes that don't follow a pattern
    switch (chip8->opcode)
    {
    case 0x00EE:
        _00EE(chip8);
        return;
    default:
        return;
    }
}

uint8_t* findAddressReg(struct CHIP8* chip8, char reg) {
    switch(reg) {
        case '0':
            return &(chip8->V0);
        case '1':
            return &(chip8->V1);
        case '2':
            return &(chip8->V2);
        case '3':
            return &(chip8->V3);
        case '4':
            return &(chip8->V4);
        case '5':
            return &(chip8->V5);
    }
}

void push(struct CHIP8* chip8)
{
    chip8->STACK[chip8->SP++] = chip8->PC;
}



uint16_t pop(struct CHIP8* chip8)
{
    if(chip8->SP > 0)
        return chip8->STACK[--chip8->SP];
    else printf("[ERROR] Stack is empty; No subroutine address in the stack.\nCrashing program just in case."); exit(EXIT_FAILURE);
}
