
# CHIP-8 Interpreter

A generic interpreter for the CHIP-8 language written in C.

This interpreter passes Timendus' test suite.
## Screenshots
<p align="center">
  <img src="https://github.com/GiorgosKep/chip8/blob/main/screenshots/spaceinvaders.png" alt="Space Invaders" width="600" />
  <br />
  <sub>Screenshot 1: Space Invaders by David Winter</sub>
</p>
<p align="center">
  <img src="https://github.com/GiorgosKep/chip8/blob/main/screenshots/missile.png" alt="Missile" width="600" />
  <br />
  <sub>Screenshot 2: Missile by David Winter</sub>
</p>

## Prerequisites 
You need `gcc` along with the **SDL2** and **SDL2_mixer**.
## Installation & Compilation

    git clone https://github.com/GiorgosKep/chip8.git
    unzip chip8-main.zip
    cd chip8-main/src
    gcc chip8.c ins.c main.c -o emulator -lSDL2 -lSDL2_mixer
## Usage
You first need to run the executable; a message will pop up in the terminal, and then you need to insert the path to the ROM you want to play.

    ./emulator  
    Type ROM file path:  
    path/to/rom.ch8

## References
* [CHIP‐8 Technical Reference](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Technical-Reference)
* [CHIP-8 Instruction Set](https://github.com/mattmikolay/chip-8/wiki/CHIP%E2%80%908-Instruction-Set)
* [High-level guide to making a CHIP-8 emulator](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/)
* [Timendus' CHIP-8 Test Suite](https://github.com/Timendus/chip8-test-suite)
* [CHIP-8 Program Pack](https://github.com/kripod/chip8-roms)
