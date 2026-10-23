#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL.h>

#include "chip8.h"
#include "instructions.h"

void fetch(const struct RAM* ram, struct CHIP8* chip8)
{
    chip8->opcode = ((ram->PROGRAM_SPACE[chip8->PC - 0x200]) << 8) | (ram->PROGRAM_SPACE[(chip8->PC + 1) - 0x200]);
    chip8->PC += 2;
}

void crashMessage() {
    printf("Terminating program.\n");
}

void decode(struct CHIP8* chip8, struct RAM* ram)
{
    chip8->nibble = chip8->opcode & 0xF000;
    chip8->NNN = (chip8->opcode & 0x0FFF) - 0x200;
    chip8->NN = chip8->opcode & 0x00FF;
    chip8->N = chip8->opcode & 0x000F;
    chip8->X = (chip8->opcode & 0x0F00) >> 8;
    chip8->Y = (chip8->opcode & 0x00F0) >> 4;
    switch (chip8->nibble)
    {
        case 0x0000:
            if(chip8->opcode == 0x00EE)
                _00EE(chip8);
            else if(chip8->opcode == 0x00E0) {
                _00E0(chip8);
            }
            break;
        case 0x1000: _1NNN(chip8); break;
        case 0x2000: _2NNN(chip8); break;
        case 0x3000: _3XNN(chip8); break;
        case 0x4000: _4XNN(chip8); break;
        case 0x5000: _5XY0(chip8); break;
        case 0x6000: _6XNN(chip8); break;
        case 0x7000: _7XNN(chip8); break;
        case 0x8000:
            switch(chip8->N) {
                case 0: _8XY0(chip8); break;
                case 1: _8XY1(chip8); break;
                case 2: _8XY2(chip8); break;
                case 3: _8XY3(chip8); break;
                case 4: _8XY4(chip8); break;
                case 5: _8XY5(chip8); break;
                case 6: _8XY6(chip8); break;
                case 7: _8XY7(chip8); break;
                case 14: _8XYE(chip8); break;
                default: break;
            }
            break;
        case 0x9000: _9XY0(chip8); break;
        case 0xA000: _ANNN(chip8); break;
        case 0xB000: _BNNN(chip8); break;
        case 0xD000: _DXYN(chip8, ram); break;
        case 0xE000: 
            if(chip8->NN == 0x9E)
                _EX9E(chip8);
            else
                _EXA1(chip8); 
            break;
        case 0xF000:
            switch(chip8->NN) {
                case 0x0A: _FX0A(chip8); break;
                case 0x33: _FX33(chip8, ram); break;
                case 0x65: _FX65(chip8, ram); break;
                case 0x55: _FX55(chip8, ram); break;
                case 0x07: _FX07(chip8); break;
                case 0x15: _FX15(chip8); break;
                case 0x18: _FX18(chip8); break;
                case 0x1e: _FX1E(chip8); break;
                case 0x29: _FX29(chip8, ram); break;
                default: break;
            }
            break;
        case 0xC000: _CXNN(chip8); break;
        default: printf("ERROR; Unknown opcode: %X, at address: 0x%04X.\n", chip8->opcode, chip8->PC-2); exit(1);
    }
    //printf("Opcode: %X, at address: 0x%04X.\n", chip8->opcode, chip8->PC-2);
  
}

void push(struct CHIP8* chip8)
{
    chip8->STACK[chip8->SP++] = chip8->PC;
}

uint16_t pop(struct CHIP8* chip8)
{
    if(chip8->SP > 0) {
        return chip8->STACK[--chip8->SP];
    }
    else printf("ERROR; Stack is empty.\n"); exit(1);
}
