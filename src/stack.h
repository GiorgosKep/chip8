#ifndef STACK
#define STACK

#include <stdint.h>
#include "cpu.h"

// Stack
void push(struct CHIP8* chip8, uint16_t add);
uint16_t pop(struct CHIP8* chip8);

#endif