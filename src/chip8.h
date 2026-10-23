#ifndef CPU
#define CPU

#include <stdint.h>

struct CHIP8
{
    uint8_t V[16];
    uint16_t I, PC;
    uint16_t SP, STACK[12];
    uint8_t X, Y, last_b, DT, ST;

    uint16_t opcode, NNN, NN, nibble, N;
    uint8_t display[64 * 32];

    uint8_t keymap[16];
    int8_t chip8_key;
    uint8_t key_temp;

};

struct RAM
{
    uint8_t PROGRAM_SPACE[3584];
    uint8_t RESERVED_SPACE[512];
};

void fetch(const struct RAM* ram, struct CHIP8* chip8);
void decode(struct CHIP8* chip8, struct RAM* ram);

void push(struct CHIP8* chip8);
uint16_t pop(struct CHIP8* chip8);

void crashMessage();

#endif
