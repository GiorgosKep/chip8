#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <SDL2/SDL.h>
#include "chip8.h"
#include "instructions.h"

int8_t map_sdl_to_chip8(SDL_Scancode scancode) {
    switch (scancode) {
        case SDL_SCANCODE_1: return 1; 
        case SDL_SCANCODE_2: return 0x2; 
        case SDL_SCANCODE_3: return 0x3; 
        case SDL_SCANCODE_4: return 0xC;

        case SDL_SCANCODE_Q: return 0x4; 
        case SDL_SCANCODE_W: return 0x5; 
        case SDL_SCANCODE_E: return 0x6; 
        case SDL_SCANCODE_R: return 0xD;

        case SDL_SCANCODE_A: return 0x7; 
        case SDL_SCANCODE_S: return 0x8; 
        case SDL_SCANCODE_D: return 0x9; 
        case SDL_SCANCODE_F: return 0xE;

        case SDL_SCANCODE_Z: return 0xA; 
        case SDL_SCANCODE_X: return 0; 
        case SDL_SCANCODE_C: return 0xB; 
        case SDL_SCANCODE_V: return 0xF;
        
        default: return -1;
    }
}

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
    chip8->V[chip8->X] = chip8->V[chip8->X] | chip8->V[chip8->Y];
    chip8->V[0xF] = 0;
}

void _8XY2(struct CHIP8* chip8)
{ // Set VX to VX AND VY
    chip8->V[chip8->X] = chip8->V[chip8->Y] & chip8->V[chip8->X];
    chip8->V[0xF] = 0;
}

void _8XY3(struct CHIP8* chip8)
{ // Set VX to VX XOR VY
    chip8->V[chip8->X] = chip8->V[chip8->Y] ^ chip8->V[chip8->X];
    chip8->V[0xF] = 0;
}

void _8XY4(struct CHIP8* chip8)
{   /* Add the value of register VY to register VX
    Set VF to 01 if a carry occurs
    Set VF to 00 if a carry does not occur */
    uint8_t sum = chip8->V[chip8->Y] + chip8->V[chip8->X];
    chip8->V[chip8->X] = sum;
    if(sum < chip8->V[chip8->Y])
        chip8->V[15] = 1;
    else chip8->V[15] = 0;
}

void _8XY5(struct CHIP8* chip8)
{   /* Subtract the value of register VY from register VX
    Set VF to 00 if a borrow occurs
    Set VF to 01 if a borrow does not occur */
    uint8_t sub;
    uint8_t has_borrow = __builtin_sub_overflow(chip8->V[chip8->X], chip8->V[chip8->Y], &sub);
    chip8->V[chip8->X] = sub;
    if(has_borrow)
        chip8->V[15] = 0;
    else chip8->V[15] = 1;
}

void _8XY6(struct CHIP8* chip8)
{   /* Store the value of register VY shifted right one bit in register VX¹
    Set register VF to the least significant bit prior to the shift
    VY is unchanged */
    uint8_t buffer = chip8->V[chip8->Y];
    uint8_t and_buffer = buffer;
    buffer = buffer >> 1;
    chip8->V[chip8->X] = buffer; 
    chip8->V[15] = and_buffer & 1;
}

void _8XY7(struct CHIP8* chip8)
{   /* Set register VX to the value of VY minus VX
    Set VF to 00 if a borrow occurs
    Set VF to 01 if a borrow does not occur*/
    uint8_t sub;
    uint8_t has_borrow = __builtin_sub_overflow(chip8->V[chip8->Y], chip8->V[chip8->X], &sub);
    chip8->V[chip8->X] = sub;
    if(has_borrow)
        chip8->V[15] = 0;
    else chip8->V[15] = 1; 
}

void _8XYE(struct CHIP8* chip8)
{   /* Store the value of register VY shifted left one bit in register VX
    Set register VF to the most significant bit prior to the shift
    VY is unchanged */
    uint8_t buffer = chip8->V[chip8->Y];
    uint8_t and_buffer = buffer;
    buffer = buffer << 1;
    chip8->V[chip8->X] = buffer;
    chip8->V[15] = (and_buffer & 0x80) >> 7;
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

void _FX65(struct CHIP8* chip8, struct RAM* ram)
{ // Add the value stored in register VX to register I
    for(int i = 0; i <= chip8->X; i++) {
        uint16_t addr = chip8->I + i;
        if(addr < 0x200)
            chip8->V[i] = ram->RESERVED_SPACE[addr];
        else if(addr < 0xE00)
            chip8->V[i] = ram->PROGRAM_SPACE[addr - 0x200];
        else 
        {
            printf("ERROR; Bulk Load instruction attempted to access out of bounds memory address.\n");
            exit(EXIT_FAILURE);
        }
    }
    chip8->I = chip8->I + chip8->X + 1;
}

void _FX55(struct CHIP8* chip8, struct RAM* ram)
{ // Store registers V0 through VX in memory starting at location I
    for(int i = 0; i <= chip8->X; i++) {
        uint16_t addr = chip8->I + i;
        if(addr < 0x200) {
            ram->RESERVED_SPACE[addr] = chip8->V[i];
        }
        else if(addr < 0xE00) {
            ram->PROGRAM_SPACE[addr - 0x200] = chip8->V[i];
        }
        else 
        {
            printf("ERROR; Bulk Store instruction attempted to access out of bounds memory address.\n");
            exit(EXIT_FAILURE);
        }
    }
    chip8->I = chip8->I + chip8->X + 1;
}


void _FX33(struct CHIP8* chip8, struct RAM* ram)
{ // Save value from VX register into the memory location I points at (in BCD form)
    uint16_t addr = chip8->I;
    
    uint8_t num = chip8->V[chip8->X];
    uint8_t first = num / 100;
    uint8_t second = (num / 10) % 10;
    uint8_t third = num % 10;

    if(addr < 0x200)
    {
        ram->RESERVED_SPACE[addr] = first;
        if((addr + 1)  < 0x200)
            ram->RESERVED_SPACE[addr + 1] = second;
        if((addr + 2) < 0x200)
            ram->RESERVED_SPACE[addr + 2] = third;
    }
    else if(addr < 0xE00)
    {
        ram->PROGRAM_SPACE[addr- 0x200] = first;
        ram->PROGRAM_SPACE[addr- 0x200 + 1] = second;
        ram->PROGRAM_SPACE[addr- 0x200 + 2] = third;
    }
    else 
    {
        printf("ERROR; BCD Store instruction attempted to access out of bounds memory address.\n");
        exit(EXIT_FAILURE);
    }
}


void _FX29(struct CHIP8* chip8, struct RAM* ram)
{ // Set I to the memory (chip8->vx) of the sprite data corresponding to the hexadecimal digit stored in register VX
    chip8->I = 0x50 + (chip8->V[chip8->X] * 5);
}

void _EX9E(struct CHIP8* chip8)
{ // Skip the following instruction if
    if(chip8->keymap[chip8->V[chip8->X]] == 1)
    {
        chip8->PC += 2;
    } 
}

void _EXA1(struct CHIP8* chip8)
{ // Skip the following instruction if
    if(chip8->keymap[chip8->V[chip8->X]] == 0)
    {
        chip8->PC += 2;
    } 
}

void _FX0A(struct CHIP8* chip8)
{ // Store base 16 value of keypress when released in VX register
    if (chip8->keymap[chip8->chip8_key] == 1)
    {
        chip8->key_temp = chip8->chip8_key;
    }
    if ((chip8->key_temp == chip8->chip8_key) && (chip8->keymap[chip8->chip8_key] == 0))
    {
        chip8->V[chip8->X] = chip8->chip8_key;
        return;
    }
    chip8->PC-=2;
}

void _DXYN(struct CHIP8* chip8, struct RAM* ram)
{   /* Draw a sprite at position VX, VY with N bytes of sprite data starting at the address stored in I
    Set VF to 01 if any set pixels are changed to unset, and 00 otherwise */
    chip8->V[0xF] = 0;
    uint8_t sprite_b;
    uint8_t vx = chip8->V[chip8->X] % 64;
    uint8_t vy = chip8->V[chip8->Y] % 32;

    for(int i = 0; i < chip8->N; i++)
    {
        if((vy + i) >= 32) 
            break;
        uint16_t full_address = chip8->I + i;
        if(chip8->I < 0x200)
            sprite_b = ram->RESERVED_SPACE[full_address];
        else if(chip8->I < 0xE00)
            sprite_b = ram->PROGRAM_SPACE[full_address - 0x200];
        else{
            printf("ERROR; Draw instruction attempted to access out of bounds memory address.\n");
            exit(1);
        }
        for(int j = 0; j < 8; j++)
        {
            if((vx + j) >= 64) 
                break;
            if((sprite_b & (0x80 >> j)) != 0) 
            {
                int pixel_index = ((vy + i) * 64) + vx + j;
                if(chip8->display[pixel_index] == 1)
                    chip8->V[0xF] = 1;
                chip8->display[pixel_index] ^= 1;
            }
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
