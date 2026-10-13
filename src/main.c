#include <stdio.h>
#include <stdint.h>

void fetch();
void decode();

// Execution
void _1NNN();
void _2NNN();
void _00EE();
void _3XNN();
void _4XNN();

uint8_t* findAddressReg(char reg);

// Stack
void push(uint16_t add);
uint16_t pop();

struct RAM
{
    uint8_t PROGRAM_SPACE[3583];
    uint8_t RESERVED_SPACE[512];
};

struct RAM ram = {{0}, { // WIP
                           0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
                           0x20, 0x60, 0x20, 0x20, 0x70, // 1
                           0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
                           0xF0, 0x10, 0xF0, 0x10, 0xF0  // 3
                       }};

struct CHIP8
{
    uint8_t V0, V1, V2, V3, V4, V5, V6, V7, V8, V9, VA, VB, VC, VD, VE, VF;
    uint16_t I, PC;
    uint16_t SP, STACK[16];
};

struct CHIP8 chip8;

uint8_t byte1, byte2, X, *address;
uint16_t opcode, NNN, NN;
uint16_t nibble;

int main()
{
    // Example
    ram.PROGRAM_SPACE[0] = 0x32;
    ram.PROGRAM_SPACE[1] = 0x12;

    ram.PROGRAM_SPACE[2] = 0x65;
    ram.PROGRAM_SPACE[3] = 0x23;

    ram.PROGRAM_SPACE[4] = 0x42;
    ram.PROGRAM_SPACE[5] = 0x12;
    chip8.PC = 0x200;
    
    for (int i = 0; i < 5; i++)
    {
        fetch();
        decode();
    }

    return 0;
}

void fetch()
{
    byte1 = ram.PROGRAM_SPACE[chip8.PC - 0x200];
    byte2 = ram.PROGRAM_SPACE[(chip8.PC + 1) - 0x200];
    opcode = (byte1 << 8) | byte2;
    chip8.PC += 2;
}

void decode()
{
    nibble = opcode & 0xF000;
    switch (nibble)
    {
    case 0x1000:
        NNN = opcode & 0x0FFF;
        _1NNN();
        return;
    case 0x2000:
        NNN = opcode & 0x0FFF;
        _2NNN();
        return;
    case 0x3000:
        NN = opcode & 0x00FF;
        //chip8.V2 = NN;
        X = (opcode & 0x0F00) >> 8;
        address = findAddressReg(X + '0');
        _3XNN();
        return;
    case 0x4000:
        NN = opcode & 0x00FF;
        //chip8.V2 = 65;
        X = (opcode & 0x0F00) >> 8;
        address = findAddressReg(X + '0');
        _4XNN();
        return;
    default:
        return;
    }
    // Special opcodes that don't follow a pattern
    switch (opcode)
    {
    case 0x00EE:
        _00EE();
        return;
    default:
        return;
    }
}

void _1NNN()
{ // Jump to address NNN
    chip8.PC = opcode & 0xFFF;
}

void _2NNN()
{ // Call subroutine at address NNN
    push(chip8.PC);
    chip8.PC = opcode & 0xFFF;
}

void _3XNN()
{ // Skip the following instruction if the value of register VX equals NN
    if(*address == NN) {
        chip8.PC += 2;
    } 
}

void _4XNN()
{ // Skip the following instruction if the value of register VX is not equal to NN
    if(*address != NN) {
        chip8.PC += 2;
    } 
}

void _00EE()
{ // Return from subroutine
    chip8.PC = pop();
}

void push(uint16_t add)
{
    chip8.STACK[chip8.SP++] = add;
}

uint16_t pop()
{
    return chip8.STACK[--chip8.SP];
}

uint8_t* findAddressReg(char reg) {
    switch(reg) {
        case '0':
            return &(chip8.V0);
        case '1':
            return &(chip8.V1);
        case '2':
            return &(chip8.V2);
        case '3':
            return &(chip8.V3);
        case '4':
            return &(chip8.V4);
        case '5':
            return &(chip8.V5);
        default:
            return NULL;
    }
}