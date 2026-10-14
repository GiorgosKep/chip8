#include <stdint.h>
#include "chip8.h"
#include "ins.h"

void _1NNN(struct CHIP8* chip8)
{ // Jump to address NNN
    chip8->PC = chip8->opcode & 0xFFF;
}

void _2NNN(struct CHIP8* chip8)
{ // Call subroutine at address NNN
    push(chip8);
    chip8->PC = chip8->opcode & 0xFFF;
}

void _3XNN(struct CHIP8* chip8, uint8_t* address)
{ // Skip the following instruction if the value of register VX equals NN
    if(*address == chip8->NN) {
        chip8->PC += 2;
    } 
}

void _4XNN(struct CHIP8* chip8, uint8_t* address)
{ // Skip the following instruction if the value of register VX is not equal to NN
    if(*address != chip8->NN) {
        chip8->PC += 2;
    } 
}

void _5XY0(struct CHIP8* chip8, uint8_t* addressX, uint8_t* addressY)
{ // Skip the following instruction if the value of register VX is equal to VY
    if(*addressX == *addressY) {
        chip8->PC += 2;
    } 
}

void _6XNN(struct CHIP8* chip8, uint8_t* address)
{ // Skip the following instruction if the value of register VX is not equal to NN
    *address = chip8->NN; 
}

void _7XNN(struct CHIP8* chip8, uint8_t* address)
{ // Skip the following instruction if the value of register VX is not equal to NN
    *address += chip8->NN; 
}

void _00EE(struct CHIP8* chip8)
{ // Return from subroutine
    chip8->PC = pop(chip8);
}