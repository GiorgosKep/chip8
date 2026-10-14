#include "cpu.h"
#include <stdint.h>

void push(struct CHIP8* chip8, uint16_t add)
{
    chip8->STACK[chip8->SP++] = add;
}

uint16_t pop(struct CHIP8* chip8)
{
    return chip8->STACK[--chip8->SP];
}