#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include "chip8.h"
#include "instructions.h"

const uint8_t CHIP8_FONTSET[80] = {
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
};

struct CHIP8 chip8;
struct RAM ram;

int main()
{
    memcpy(&ram.RESERVED_SPACE[0x50], CHIP8_FONTSET, sizeof(CHIP8_FONTSET));
    memset(chip8.keymap, 0, sizeof(chip8.keymap));
    atexit(crashMessage);
    FILE *fptr;
    char rom[250];

    printf("Type ROM file path or its name (if it only exists within the same folder as the interpreter binary): \n");

    scanf("%250s", &rom);
    fptr = fopen(rom, "rb");
    if(fptr == NULL) {
        printf("ERROR; Could not load ROM file.\n");
        return 1;
    } else
        printf("SUCCESS; ROM file is loaded.\n");
    fread(ram.PROGRAM_SPACE, sizeof(uint8_t), 3584, fptr);
    
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
        SDL_Log("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        fclose(fptr);
        return 1;
    }
    
    SDL_Window* window = SDL_CreateWindow
    (
        "CHIP-8 Interpreter", 
        SDL_WINDOWPOS_CENTERED, 
        SDL_WINDOWPOS_CENTERED, 
        640, 
        320, 
        SDL_WINDOW_SHOWN
    );
    SDL_StopTextInput();
    if(!window) {
        printf("ERROR; Failed to create a window: %s", SDL_GetError());
        fclose(fptr);
        return 1;
    }

    SDL_Surface* surface = SDL_GetWindowSurface(window);
    SDL_Surface* rom_s = SDL_CreateRGBSurface(0, 64, 32, 32, 0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF);

    if (!rom_s) {
        SDL_Log("ERROR; Surface creation failed: %s", SDL_GetError());
        fclose(fptr);
        return 1;
    }
    int result = Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024);
    if(result != 0)
        exit(0);
    Mix_Music* sound = Mix_LoadMUS("custom_sound.wav");
    if(!sound ) {
        printf("Failed to load music or sound: %s", Mix_GetError());
    }
    Mix_PlayMusic( sound, -1 );
    Mix_PauseMusic();
    chip8.PC = 0x200;
    SDL_Event ev;
    uint8_t running = 1;
    while(running) // Program loop
    {
        while (SDL_PollEvent( &ev ) != 0) 
        {
            switch (ev.type) 
            {
                case SDL_QUIT:
                    running = 0;
                    break;
                case SDL_KEYDOWN:
                    chip8.chip8_key = map_sdl_to_chip8(ev.key.keysym.scancode);
                    if (chip8.chip8_key != -1) 
                        chip8.keymap[chip8.chip8_key] = 1;
                    break;
                case SDL_KEYUP:
                    chip8.chip8_key = map_sdl_to_chip8(ev.key.keysym.scancode);
                    if (chip8.chip8_key != -1) 
                        chip8.keymap[chip8.chip8_key] = 0;
                    break;
		    }
	    }
        if(chip8.DT > 0) chip8.DT--;
        if(chip8.ST > 0)
        {
            if(Mix_PausedMusic())
                Mix_ResumeMusic();
            chip8.ST--;
        }
        else
        {
            if(!Mix_PausedMusic() && Mix_PlayingMusic())
                Mix_PauseMusic();
        }
        for(int i = 0; i < 8; i++)
        {
            fetch(&ram, &chip8);    
            decode(&chip8, &ram);
        }
        SDL_LockSurface(rom_s);
        Uint32* pixels = (Uint32*)rom_s->pixels; 
        
        for (int i = 0; i < 64 * 32; i++) { 
            if (chip8.display[i] == 1) {
                pixels[i] = 0xFFFFFFFF;
            } else {
                pixels[i] = 0x000000FF;
            }
        }
        SDL_UnlockSurface(rom_s);

        SDL_BlitScaled(rom_s, NULL, surface, NULL);
        SDL_UpdateWindowSurface(window);

        SDL_Delay(16);
    }
    return 0;
}




