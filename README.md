
# CHIP-8 Interpreter

A generic interpreter for the CHIP-8 language written in C.

This interpreter passes Timendus' test suite.
## Prerequisites 
You need `gcc` along with the **SDL2** and **SDL2_mixer**.
## Installation & Compilation

    git clone https://github.com/GiorgosKep/CHIP-8-Interpreter.git
    cd CHIP-8-Interpreter
    gcc chip8.c ins.c main.c -o emulator -lSDL2 -lSDL2_mixer
## Usage
You first need to run the executable; a message will pop up in the terminal, and then you need to insert the path to the ROM you want to play.

    ./emulator  
    Type ROM file path or its name (if it only exists within the same folder as the interpreter binary):  
    path/to/rom.ch8

## References
* [CHIP‐8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference)
* [CHIP-8 Instruction Set](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Instruction-Set)
* [High-level guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
* [Timendus' CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
