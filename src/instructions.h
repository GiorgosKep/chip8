#ifndef INSTRUCTIONS
#define INSTRUCTIONS

// Instruction declarations
void _1NNN(struct CHIP8* chip8);
void _2NNN(struct CHIP8* chip8);
void _00EE(struct CHIP8* chip8);
void _3XNN(struct CHIP8* chip8);
void _4XNN(struct CHIP8* chip8);
void _5XY0(struct CHIP8* chip8);
void _6XNN(struct CHIP8* chip8);
void _7XNN(struct CHIP8* chip8);
void _8XY0(struct CHIP8* chip8);
void _8XY1(struct CHIP8* chip8);
void _8XY2(struct CHIP8* chip8);
void _8XY3(struct CHIP8* chip8);
void _8XY4(struct CHIP8* chip8);
void _8XY5(struct CHIP8* chip8);
void _8XY6(struct CHIP8* chip8);
void _8XY7(struct CHIP8* chip8);
void _8XYE(struct CHIP8* chip8);
void _9XY0(struct CHIP8* chip8);
void _FX07(struct CHIP8* chip8);
void _FX15(struct CHIP8* chip8);
void _FX18(struct CHIP8* chip8);
void _FX1E(struct CHIP8* chip8);
void _FX29(struct CHIP8* chip8, struct RAM* ram);
void _DXYN(struct CHIP8* chip8, struct RAM* ram);
void _ANNN(struct CHIP8* chip8);
void _BNNN(struct CHIP8* chip8);
void _CXNN(struct CHIP8* chip8);
void _00E0(struct CHIP8* chip8);
void _FX65(struct CHIP8* chip8, struct RAM* ram);
void _FX55(struct CHIP8* chip8, struct RAM* ram);
void _FX33(struct CHIP8* chip8, struct RAM* ram);
void _FX0A(struct CHIP8* chip8);
void _EX9E(struct CHIP8* chip8);
void _EXA1(struct CHIP8* chip8);
int8_t map_sdl_to_chip8(SDL_Scancode scancode);

#endif
