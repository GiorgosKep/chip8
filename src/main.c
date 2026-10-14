#include <stdio.h>
#include <stdint.h>
#include "ins.h"
#include "chip8.h"

struct RAM ram = {{0}, { // WIP
                           0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
                           0x20, 0x60, 0x20, 0x20, 0x70, // 1
                           0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
                           0xF0, 0x10, 0xF0, 0x10, 0xF0  // 3 ... TODO
                       }};

struct CHIP8 chip8;

int main()
{
    // Example
    // TODO: Load ROM
    ram.PROGRAM_SPACE[0] = 0x00;
    ram.PROGRAM_SPACE[1] = 0xEE;

    chip8.PC = 0x200;
    
    for (int i = 0; i < 5; i++) // Program loop
    {
        fetch(&ram, &chip8);    // Fetching opcode
        decode(&chip8);         // ...and then decoding it
    }

    return 0;
}




