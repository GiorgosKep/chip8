#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include "chip8.h"

void _1NNN(struct CHIP8* chip8)
{ // Jump to (chip8->vx) NNN
    chip8->PC = chip8->opcode & 0xFFF;
}

void _2NNN(struct CHIP8* chip8)
{ // Execute subroutine starting at (chip8->vx) NNN
    push(chip8);
    chip8->PC = chip8->opcode & 0xFFF;
}

void _3XNN(struct CHIP8* chip8)
{ // Skip the following instruction if the value of register VX equals NN
    if(chip8->V[chip8->X] == chip8->NN) {
        chip8->PC += 2;
    } 
}

void _4XNN(struct CHIP8* chip8)
{ // Skip the following instruction if the value of register VX is not equal to NN
    if(chip8->V[chip8->X] != chip8->NN) {
        chip8->PC += 2;
    } 
}

void _5XY0(struct CHIP8* chip8)
{ // Skip the following instruction if the value of register VX is equal to the value of register VY
    if(chip8->V[chip8->X] == chip8->V[chip8->Y]) {
        chip8->PC += 2;
    } 
}

void _6XNN(struct CHIP8* chip8)
{ // Store number NN in register VX
    chip8->V[chip8->X] = chip8->NN; 
}

void _7XNN(struct CHIP8* chip8)
{ // Add the value NN to register VX
    chip8->V[chip8->X] += chip8->NN; 
}

void _8XY0(struct CHIP8* chip8)
{ // Store the value of register VY in register VX
    chip8->V[chip8->X] = chip8->V[chip8->Y]; 
}

void _8XY1(struct CHIP8* chip8)
{ // Set VX to VX OR VY
    chip8->V[chip8->X] = chip8->V[chip8->Y] | chip8->V[chip8->X]; 
}

void _8XY2(struct CHIP8* chip8)
{ // Set VX to VX AND VY
    chip8->V[chip8->X] = chip8->V[chip8->Y] & chip8->V[chip8->X]; 
}

void _8XY3(struct CHIP8* chip8)
{ // Set VX to VX XOR VY
    chip8->V[chip8->X] = chip8->V[chip8->Y] ^ chip8->V[chip8->X]; 
}

void _8XY4(struct CHIP8* chip8)
{   /* Add the value of register VY to register VX
    Set VF to 01 if a carry occurs
    Set VF to 00 if a carry does not occur */
    uint8_t sum = chip8->V[chip8->Y] + chip8->V[chip8->X];
    if(sum < chip8->V[chip8->Y]) {
        chip8->V[15] = 0x01;
    } else chip8->V[15] = 0x00;
    chip8->V[chip8->X] = sum;
}

void _8XY5(struct CHIP8* chip8)
{   /* Subtract the value of register VY from register VX
    Set VF to 00 if a borrow occurs
    Set VF to 01 if a borrow does not occur */
    if(chip8->V[chip8->X] < chip8->V[chip8->Y]) {
        chip8->V[15] = 0x00;
    }
    else chip8->V[15] = 0x01;
    chip8->V[chip8->X] -= chip8->V[chip8->Y]; 
}

void _8XY6(struct CHIP8* chip8)
{   /* Store the value of register VY shifted right one bit in register VX¹
    Set register VF to the least significant bit prior to the shift
    VY is unchanged */
    chip8->V[chip8->X] = chip8->V[chip8->Y] >> 1; 
    chip8->V[15] = chip8->V[chip8->Y] & 0x01;
}

void _8XY7(struct CHIP8* chip8)
{   /* Set register VX to the value of VY minus VX
    Set VF to 00 if a borrow occurs
    Set VF to 01 if a borrow does not occur*/
    if(chip8->V[chip8->Y] < chip8->V[chip8->X]) {
        chip8->V[15] = 0x00;
    }
    else chip8->V[15] = 0x01;
    chip8->V[chip8->X] = chip8->V[chip8->Y] - chip8->V[chip8->X]; 
}

void _8XYE(struct CHIP8* chip8)
{   /* Store the value of register VY shifted left one bit in register VX
    Set register VF to the most significant bit prior to the shift
    VY is unchanged */
    chip8->V[chip8->X] = chip8->V[chip8->Y] << 1; 
    chip8->V[15] = chip8->V[chip8->Y] & 0x80;
}

void _9XY0(struct CHIP8* chip8)
{ // Skip the following instruction if the value of register VX is not equal to the value of register VY
    if(chip8->V[chip8->X] != chip8->V[chip8->Y]) {
        chip8->PC += 2;
    } 
}

void _ANNN(struct CHIP8* chip8)
{ // Store memory (chip8->vx) NNN in register I
    chip8->I = chip8->opcode & 0xFFF;
}

void _BNNN(struct CHIP8* chip8)
{ // Jump to (chip8->vx) NNN + V0
    chip8->PC = (chip8->opcode & 0xFFF) + chip8->V[0];
}

void _CXNN(struct CHIP8* chip8)
{ // Set VX to a random number with a mask of NN
    srand(time(0));
    chip8->V[chip8->X] = rand() & chip8->NN;
}

void _FX07(struct CHIP8* chip8)
{ // Store the current value of the delay timer in register VX
    chip8->V[chip8->X] = chip8->DT;
}

void _FX15(struct CHIP8* chip8)
{ // Set the delay timer to the value of register VX
    chip8->DT = chip8->V[chip8->X];
}

void _FX18(struct CHIP8* chip8)
{ // Set the sound timer to the value of register VX
    chip8->ST = chip8->V[chip8->X];
}

void _FX1E(struct CHIP8* chip8)
{ // Add the value stored in register VX to register I
    chip8->I += chip8->V[chip8->X];
}

void _FX29(struct CHIP8* chip8, struct RAM* ram)
{ // Set I to the memory (chip8->vx) of the sprite data corresponding to the hexadecimal digit stored in register VX
    chip8->I = ram->RESERVED_SPACE[chip8->V[chip8->X]];
}

void _DXYN(struct CHIP8* chip8, struct RAM* ram)
{   /* Draw a sprite at position VX, VY with N bytes of sprite data starting at the address stored in I
    Set VF to 01 if any set pixels are changed to unset, and 00 otherwise */
    
    uint8_t sprite_b;
    uint8_t vx = chip8->V[chip8->X] % 64;
    uint8_t vy = chip8->V[chip8->Y] % 32;
    for(int i = 0; i < chip8->N; i++)
    {
        if (chip8->I < 0x200) {
            sprite_b = ram->RESERVED_SPACE[chip8->I + i];
        } else {
            sprite_b = ram->PROGRAM_SPACE[chip8->I - 0x200 + i];
        }
        for(int j = 0; j < 8; j++)
        {
            if((sprite_b & 0b10000000) == 0b10000000) {
                chip8->display[chip8->V[chip8->X] + chip8->V[chip8->Y] + i + j] ^= 1;
                if(chip8->display[chip8->V[chip8->X] + chip8->V[chip8->Y] + i + j] == 0)
                    chip8->V[0xF] = 0x1;
                else
                    chip8->V[0xF] = 0x0;
            }
            sprite_b = sprite_b << 1;
        }
    }
}

void _00EE(struct CHIP8* chip8)
{ // Return from subroutine
    chip8->PC = pop(chip8);
}

void _00E0(struct CHIP8* chip8)
{ // Clear screen
    memset(chip8->display, 0, sizeof(chip8->display));
}
