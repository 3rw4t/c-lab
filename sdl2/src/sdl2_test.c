#include "myGame.h"
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define IMAGE_PATH "media/image2.png"
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 600
#define TEXT_SIZE 67
#define FONT_PATH "media/COMIC.TTF"
#define TEXT_STRING "Hello world"

int main(){
    srand(time(NULL));
    struct myGame * game = newGame("SDL2 Test", WINDOW_WIDTH, WINDOW_HEIGHT);
    if(!game) return 1;
    // We start and clean it if it fails.
    if(startGame(game)) cleanGame(game);
    if(loadMedia(game, IMAGE_PATH, FONT_PATH, TEXT_SIZE)) cleanGame(game);

    SDL_Color my_color = {
        .r = 255,
        .g = 255,
        .b = 255,
        .a = 255
    };
    

    // https://wiki.libsdl.org/SDL2_ttf/TTF_RenderText_Blended
    // (SDL_Surface *) Returns a new 32-bit, ARGB surface, or NULL if there was an error.
    SDL_Surface * surface = TTF_RenderText_Blended(game->font, TEXT_STRING, my_color);
    if(!surface){
        fprintf(stderr, "Error creating font: %s", TTF_GetError());
        return 1;
    }
    SDL_Rect text_rect = {0,0,0,0};
    text_rect.h = surface->h;
    text_rect.w = surface->w;
    text_rect.x = (WINDOW_WIDTH - surface->w)/2;
    text_rect.y = (WINDOW_HEIGHT - surface->h);
    SDL_Texture * text_texture = SDL_CreateTextureFromSurface(game->renderer, surface);

    if(!text_texture){
        fprintf(stderr, "Error creating text texture: %s", SDL_GetError());
        return 1;
    }


    // https://wiki.libsdl.org/SDL2/SDL_RenderClear
    // Clear the current rendering target with the drawing color.
    SDL_RenderClear(game->renderer);

    // https://wiki.libsdl.org/SDL2/SDL_RenderPresent
    // Update the screen with any rendereing performed since the previous call 
    SDL_RenderPresent(game->renderer);


    //https://wiki.libsdl.org/SDL2/SDL_Delay
    // Wait a specified number of milliseconds before returning
    SDL_Delay(30);
    SDL_SetRenderDrawColor(game->renderer, 0,0,0, 0);
    // Opens the game until it's manually closed clicking the (x) in the window manager or pressing the ESC key
    while(true){
        // checking for all events
        // https://wiki.libsdl.org/SDL2/SDL_Event
        SDL_Event event;
        // loads an event in event
        // List of event types https://wiki.libsdl.org/SDL2/SDL_PollEvent
        while(SDL_PollEvent(&event)){
            switch (event.type){
            case SDL_QUIT:
                cleanGame(game);
                break;
            case SDL_KEYDOWN:
                
                switch (event.key.keysym.scancode){
                // List of scancodes: https://wiki.libsdl.org/SDL2/SDL_Scancode
                case SDL_SCANCODE_ESCAPE:
                    cleanGame(game);
                    break;
                case SDL_SCANCODE_SPACE:
                    // change the background color to a random color upon pressing the space key
                    // https://wiki.libsdl.org/SDL2/SDL_SetRenderDrawColor
                    // the values 3 values in the middle corresponds RGB from 0 to 255, value is for opacity
                    int randNumbers[3];
                    for (int i = 0;i < 3; randNumbers[i++] = rand()%256 );
                    SDL_SetRenderDrawColor(game->renderer, randNumbers[0], randNumbers[1], randNumbers[2], 0);
                    SDL_Log("Space key pressed: Changing background color to: #%x%x%x", randNumbers[0], randNumbers[1], randNumbers[2]);
                    break;
                default:
                    SDL_Log("Unhandled Key press Event!");
                    break;
                }
                break;
            case SDL_MOUSEMOTION:
                // https://wiki.libsdl.org/SDL2/SDL_Log
                // Printing mouse pos
                // SDL_Log("Current mouse position is: (%d, %d)", event.motion.x, event.motion.y);
                break;
            default:

                break;
            }
        }
        SDL_RenderClear(game->renderer);

        // https://wiki.libsdl.org/SDL2/SDL_RenderCopy
        // Copies a portion of the texture to the render file
        // 
        SDL_RenderCopy(game->renderer, game->texture, NULL, NULL);

        SDL_RenderCopy(game->renderer, text_texture, NULL, &text_rect);



        SDL_RenderPresent(game->renderer);
        SDL_Delay(16);
    }



    cleanGame(game);
    printf("Game started successfuly\n");
    return 0;
}

