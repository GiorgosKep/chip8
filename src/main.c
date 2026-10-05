#include <stdio.h>
#include <stdint.h>
#include <windows.h>

struct RAM {
    uint8_t PROGRAM_DATA[3583];
    uint8_t RESERVED[512];
};
struct RAM ram = {{0}, {
    0xF0, 0x90, 0x90, 0x90, 0xF0,   // 0
    0x20, 0x60, 0x20, 0x20, 0x70    // 1 ...
}};
struct CHIP8 {
    uint8_t V0, V1, V2, V3, V4, V5, V6, V7, V8, V9, VA, VB, VC, VD, VE, VF;
    uint16_t I;
    uint8_t DT, ST;
    uint16_t PC;
    uint8_t SP;
};
struct CHIP8 chip8;
int main() {
    //printf("Hello world!");
    // float T = 16.666666667;
    // while(chip8.DT > 0) {
    //     Sleep(T);
    //     chip8.DT--;
    // }
    //printf("DT deactivated.\n");
    return 0;
}