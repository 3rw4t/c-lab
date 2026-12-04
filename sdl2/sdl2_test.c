#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Struct of the "game"

struct myGame{

    char * title;
    int width;
    int height;

    // The space where the thing will be running
    SDL_Window * window;

    // The thing that runs
    SDL_Renderer * renderer;

    // texture in the renderer
    SDL_Texture * texture;
};

// Creating a new game
struct myGame * newGame(char * title, int width, int height);

// Function to handle errors etc
int startGame(struct myGame * game);

// Cleans memory of the game
void cleanGame(struct myGame * game);

// loads the image in the specified path as a texture in the game struct
int loadMedia(struct myGame * game, char * src);

int main(){
    srand(time(NULL));
    struct myGame * game = newGame("SDL2 Test", 800, 600);
    if(!game) return 1;
    // We start and clean it if it fails.
    if(startGame(game)) cleanGame(game);
    if(loadMedia(game, "image2.png")) cleanGame(game);


    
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
                    SDL_SetRenderDrawColor(game->renderer, rand()%256, rand()%256, rand()%256, 0);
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

        // https://wiki.libsdl.org/SDL2/SDL_RenderCopy
        // Copies a portion of the texture to the render file
        // 
        SDL_RenderCopy(game->renderer, game->texture, NULL, NULL);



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

    // -----------------------------------SDL_image--------------------------------------------------------------------
    // We'll initialize SDL_image first, and then the SDL windows and renderer. I believe SDL_image just helps working 
    // with pns, jpgs, etc. Otherwise, only bitmaps are supported (future me check this)

    // https://wiki.libsdl.org/SDL2_image/IMG_Init
    // Saving the return value of the initialization of SDL_image
    // It returns all currently initialized flags
    
    int IMG_init_value = IMG_Init(IMG_INIT_PNG);

    // Value of IMG_INIT_PNG    = 0x00000002 (https://github.com/libsdl-org/SDL_image/blob/SDL2/include/SDL_image.h line 98)

    // Check against the mask. If the corresponding bit is = 0, print the error
    if (!(IMG_init_value & 0x2)) {

        // https://wiki.libsdl.org/SDL2_image/IMG_GetError
        fprintf(stderr, "Error initializing SDL_image: %s", IMG_GetError());

        return 1;

    }


    // --------------------------------------SDL-------------------------------------------------------------------------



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
    new->texture = NULL;

    return new;
}

// Cleans game memory and exits
void cleanGame(struct myGame * game){
    
    // The order is important. Everything should be destroyed in the reverse of the order it was created. Check newGame(for that)
    if(game->texture) SDL_DestroyTexture(game->texture);
    if(game->renderer) SDL_DestroyRenderer(game->renderer);
    if(game->window) SDL_DestroyWindow(game->window);
    // https://wiki.libsdl.org/SDL2_image/IMG_Quit
    IMG_Quit();
    SDL_Quit();
    free(game->title);
    free(game);
    exit(0);
}


// loading images
int loadMedia(struct myGame * game, char * src){

    //https://wiki.libsdl.org/SDL2_image/IMG_LoadTexture
    game->texture = IMG_LoadTexture(game->renderer, src);

    if(!(game->texture)){
        fprintf(stderr, "Error creating texture: %s", IMG_GetError());
        return 1;
    }

    return 0;

}