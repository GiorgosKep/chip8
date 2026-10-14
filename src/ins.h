#ifndef INSTRUCTION
#define INSTRUCTION

#include <stdint.h>
#include "chip8.h"

// Instruction declarations
void _1NNN(struct CHIP8* chip8);
void _2NNN(struct CHIP8* chip8);
void _00EE(struct CHIP8* chip8);
void _3XNN(struct CHIP8* chip8, uint8_t* address);
void _4XNN(struct CHIP8* chip8, uint8_t* address);
void _5XY0(struct CHIP8* chip8, uint8_t* addressX, uint8_t* addressY);
void _6XNN(struct CHIP8* chip8, uint8_t* address);
void _7XNN(struct CHIP8* chip8, uint8_t* address);

#endif