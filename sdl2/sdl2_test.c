#include <stdio.h>
#include <SDL2/SDL.h>
#include <string.h>
#include <stdlib.h>

// Struct of the "game"

struct myGame{

    char * title;
    int width;
    int height;

    // The space where the thing will be running
    SDL_Window * window;

    // The thing that runs
    SDL_Renderer * renderer;
};

// Creating a new game
struct myGame * newGame(char * title, int width, int height);

// Function to handle errors etc
int startGame(struct myGame * game);

// Cleans memory of the game
void cleanGame(struct myGame * game);




int main(){

    struct myGame * game = newGame("SDL2 Test", 800, 600);
    if(!game) return 1;
    // We start and clean it if it fails.
    if(startGame(game))
    {
        cleanGame(game);
        exit(1);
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

    // Opens the game until it's manually closed clicking the (x) in the window manager or pressing the ESC key
    while(true){
        // checking for all events
        // https://wiki.libsdl.org/SDL2/SDL_Event
        SDL_Event event;
        // loads an event in event
        // https://wiki.libsdl.org/SDL2/SDL_PollEvent
        while(SDL_PollEvent(&event)){
            switch (event.type){
            case SDL_QUIT:
                cleanGame(game);
                break;
            case SDL_KEYDOWN:
                switch (event.key.keysym.scancode){
                case SDL_SCANCODE_ESCAPE:
                    cleanGame(game);
                    break;
                default:
                    break;
                }
            case SDL_MOUSEMOTION:
                // https://wiki.libsdl.org/SDL2/SDL_Log
                // Printing mouse pos
                SDL_Log("Current mouse position is: (%d, %d)", event.motion.x, event.motion.y);

            default:
                SDL_Log("Unhandled Event!");

                break;
            }
        }
        SDL_RenderClear(game->renderer);
        SDL_RenderPresent(game->renderer);
        SDL_Delay(16);
    }



    cleanGame(game);
    printf("Game started successfuly\n");
    return 0;
}


int startGame(struct myGame * game){

    // Chose that flag to init "everything", more details/flags in https://wiki.libsdl.org/SDL2/SDL_Init
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Creating the window
    // https://wiki.libsdl.org/SDL2/SDL_CreateWindow
    // Returns a pointer to a window
    game->window = SDL_CreateWindow(game->title, SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED, game->width, game->height, 0);
    if(!game->window){
        fprintf(stderr, "Error creating window: %s\n", SDL_GetError());
        return 1;
    }


    // Creating the renderer
    // https://wiki.libsdl.org/SDL2/SDL_CreateRenderer
    // SDL_CreateRenderer: SDL_Window *, int index, int flags -> SDL_Renderer*
    // Returns a pointer to the renderer
    game->renderer = SDL_CreateRenderer(game->window, -1, 0);
    if(!game->renderer){
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return 1;
    }

    return 0;
}

// Creating a new game

struct myGame * newGame(char * title, int width, int height){
    struct myGame * new  = malloc(sizeof(struct myGame));

    // if malloc recturns NULL
    if(!new){
        printf("Error creating the new game\n");
        return NULL;
    }

    

    new->title = strdup(title);
    new->width = width;
    new->height = height;
    new->window = NULL;
    new->renderer = NULL;

    return new;
}

// Cleans game memory and exits
void cleanGame(struct myGame * game){
    
    // The order is important. Everything should be destroyed in the reverse of the order it was created. Check newGame(for that)
    if(game->renderer) SDL_DestroyRenderer(game->renderer);
    if(game->window) SDL_DestroyWindow(game->window);
    SDL_Quit();
    free(game->title);
    free(game);
    exit(0);
}

