#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>
//#include <sys/ddi.h>

#include "chip8.h"

struct RAM ram = {{0}, { 
                            0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
                            0x20, 0x60, 0x20, 0x20, 0x70, // 1
                            0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
                            0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
                            0x90, 0x90, 0xF0, 0x10, 0x10, // 4
                            0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
                            0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
                            0xF0, 0x10, 0x20, 0x40, 0x40, // 7
                            0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
                            0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
                            0xF0, 0x90, 0xF0, 0x90, 0x90, // A
                            0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
                            0xF0, 0x80, 0x80, 0x80, 0xF0, // C
                            0xE0, 0x90, 0x90, 0x90, 0xE0, // D
                            0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
                            0xF0, 0x80, 0xF0, 0x80, 0x80  // F
                       }};
struct CHIP8 chip8;

int main()
{
    atexit(crashMessage);
    FILE *fptr;
    fptr = fopen("ibm_logo.ch8", "rb");
    if(fptr == NULL) {
        printf("ERROR; Couldn't load ROM file.\n");
        return 1;
    } else
        printf("SUCCESS; ROM file loaded.\n");
    fread(ram.PROGRAM_SPACE, sizeof(uint8_t), 3584, fptr);
    
    chip8.PC = 0x200;

    uint8_t boolean = 0;
    while(!boolean) // Program loop
    {
        fetch(&ram, &chip8);    // Fetching opcode
        decode(&chip8, &ram);   // and then decoding it
    }
    return 0;
}




