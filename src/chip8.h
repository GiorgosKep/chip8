#ifndef CPU
#define CPU

#include <stdint.h>

struct CHIP8
{
    uint8_t V0, V1, V2, V3, V4, V5, V6, V7, V8, V9, VA, VB, VC, VD, VE, VF;
    uint16_t I, PC;
    uint16_t SP, STACK[16];
    uint8_t X, Y;
    uint16_t opcode, NNN, NN, nibble;
};

struct RAM
{
    uint8_t PROGRAM_SPACE[3583];
    uint8_t RESERVED_SPACE[512];
};


void fetch(struct RAM* ram, struct CHIP8* chip8);
void decode(struct CHIP8* chip8);
uint8_t* findAddressReg(struct CHIP8* chip8, char reg);

void push(struct CHIP8* chip8);
uint16_t pop(struct CHIP8* chip8);

#endif