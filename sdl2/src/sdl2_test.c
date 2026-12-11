#include "myGame.h"
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define IMAGE_PATH "media/image.png"
#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 600

#define PLAYER_SPRITE_PATH "media/image2.png"
#define PLAYER_VEL 10

#define TEXT_SIZE 67
#define FONT_PATH "media/papyrus.ttf"
#define TEXT_STRING "Hello world"
#define WINDOW_NAME "SDL2 Test"


int main(){
    int d = 0;
    srand(time(NULL));
    struct myGame * game = newGame(WINDOW_NAME, WINDOW_WIDTH, WINDOW_HEIGHT);
    if(!game) return 1;
    // We start and clean it if it fails.
    if(startGame(game)) cleanGame(game);
    if(loadMedia(game, IMAGE_PATH, FONT_PATH, TEXT_SIZE)) cleanGame(game);

    int xvel = 2, yvel= 2, textx= 0,texty = 0;

    struct player * player = create_player(game, PLAYER_SPRITE_PATH, PLAYER_VEL);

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
        d++;
        if(textx > WINDOW_WIDTH - 349 || textx + xvel < 0 ) xvel = -xvel;
        if(texty > WINDOW_HEIGHT - 94 || texty + yvel < 0 ) yvel = -yvel;
        textx += xvel;
        texty += yvel;
        // checking for all events
        // https://wiki.libsdl.org/SDL2/SDL_Event
        SDL_Event event;
        // loads an event in event
        // List of event types https://wiki.libsdl.org/SDL2/SDL_PollEvent
        while(SDL_PollEvent(&event)){
            switch (event.type){
            case SDL_QUIT:
                destroy_player(player);
                cleanGame(game);
                break;
            case SDL_KEYDOWN:
                
                switch (event.key.keysym.scancode){
                // List of scancodes: https://wiki.libsdl.org/SDL2/SDL_Scancode
                case SDL_SCANCODE_ESCAPE:

                    destroy_player(player);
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

        // https://wiki.libsdl.org/SDL2/SDL_RenderCopy
        // Copies a portion of the texture to the render file
        // 
        SDL_RenderClear(game->renderer);
        SDL_RenderCopy(game->renderer, game->texture, NULL, NULL);
        renderTextGame(game, TEXT_STRING, 255, 255 ,255 ,255, textx, texty) ;
        update_player(game, player);
        render_player(game, player);
        SDL_RenderPresent(game->renderer);
        SDL_Delay(5);
    }



    cleanGame(game);
    printf("Game started successfuly\n");
    return 0;
}

