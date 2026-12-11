#include "myGame.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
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
    new->font = NULL;
    new->keyboard_state = SDL_GetKeyboardState(NULL);
    return new;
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

    // --------------------------------------SDL-TTF----------------------------------------------------------------------

    // https://wiki.libsdl.org/SDL2_ttf/TTF_Init
    // (int) Returns 0 on success, -1 on error.
    int TTF_init_value = TTF_Init();
    if (TTF_init_value) {
        // https://wiki.libsdl.org/SDL2_ttf/TTF_GetError
        fprintf(stderr, "Error initializing SDL_ttf: %s", TTF_GetError());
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



// Cleans game memory and exits
void cleanGame(struct myGame * game){
    
    // The order is important. Everything should be destroyed in the reverse of the order it was created. Check newGame(for that)
    if(game->font) TTF_CloseFont(game->font);
    if(game->texture) SDL_DestroyTexture(game->texture);
    if(game->renderer) SDL_DestroyRenderer(game->renderer);
    if(game->window) SDL_DestroyWindow(game->window);
    
    // https://wiki.libsdl.org/SDL2_image/IMG_Quit
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    free(game->title);
    free(game);
    exit(0);
}


// loading images
int loadMedia(struct myGame * game, char * image_path, char * font_path, int font_size){

    //https://wiki.libsdl.org/SDL2_image/IMG_LoadTexture
    game->texture = IMG_LoadTexture(game->renderer, image_path);

    if(!(game->texture)){
        fprintf(stderr, "Error creating texture: %s", IMG_GetError());
        return 1;
    }
    // https://wiki.libsdl.org/SDL2_ttf/TTF_OpenFont
    // Create a font from a file, using a specified point size.
    game->font = TTF_OpenFont(font_path, font_size);

    if(!(game->font)){
        fprintf(stderr, "Error creating font: %s", TTF_GetError());
        return 1;
    }
    return 0;

}

// Renders the text on the game
int  renderTextGame(struct myGame * game, char * text, uint8_t r,uint8_t g,uint8_t b, uint8_t a, int x , int y){


    SDL_Color my_color = {
        .r = r,
        .g = g,
        .b = b,
        .a = a
    };
    

    // https://wiki.libsdl.org/SDL2_ttf/TTF_RenderText_Blended
    // (SDL_Surface *) Returns a new 32-bit, ARGB surface, or NULL if there was an error.
    SDL_Surface * surface = TTF_RenderText_Blended(game->font, text, my_color);

    if(!surface){
        fprintf(stderr, "Error creating font: %s", TTF_GetError());
        return 1;
    }
    SDL_Rect text_rect = {0,0,0,0};
    text_rect.h = surface->h;
    text_rect.w = surface->w;
    text_rect.x = x;
    text_rect.y = y;
    SDL_Texture * text_texture = SDL_CreateTextureFromSurface(game->renderer, surface);

    if(!text_texture){
        fprintf(stderr, "Error creating text texture: %s", SDL_GetError());
        return 1; 
    }
    SDL_RenderCopy(game->renderer, text_texture, NULL, &text_rect);
    SDL_FreeSurface(surface);
    SDL_DestroyTexture(text_texture);

    return 0;
}

struct player * create_player (struct myGame * game, char * sprite_path, int vel){
    struct player * player = malloc(sizeof(struct player));

    player->texture = NULL;
    player->vel = vel;

    SDL_Rect * rect = malloc(sizeof(SDL_Rect));
    
    rect->x = 0;
    rect->y = 0;
    
    player->rect = rect;
    
    player->texture = IMG_LoadTexture(game->renderer, sprite_path);
    if(!player->texture) {
        fprintf(stderr, "Error loading sprite texture: %s\n", IMG_GetError());
    }
    
    SDL_QueryTexture(player->texture, NULL, NULL, &player->rect->w, &player->rect->h);

    return player;
}

void update_player(struct myGame * game, struct player * player){
    if(game->keyboard_state[SDL_SCANCODE_A] || game->keyboard_state[SDL_SCANCODE_LEFT]){
        player->rect->x = MAX(player->rect->x - player->vel, 0);
    }
    if(game->keyboard_state[SDL_SCANCODE_D] || game->keyboard_state[SDL_SCANCODE_RIGHT]){
        player->rect->x = MIN(player->rect->x + player->vel, game->width - player->rect->w);
    }
    if(game->keyboard_state[SDL_SCANCODE_W] || game->keyboard_state[SDL_SCANCODE_UP]){
        player->rect->y = MAX(player->rect->y - player->vel, 0);
    }
    if(game->keyboard_state[SDL_SCANCODE_S] || game->keyboard_state[SDL_SCANCODE_DOWN]){
        player->rect->y = MIN(player->rect->y + player->vel, game->height - player->rect->h);
    }
    
}


void render_player(struct myGame * game, struct player * player){
    SDL_RenderCopy(game->renderer, player->texture, NULL, player->rect);

}

void destroy_player(struct player * player){
    if (!player) return;
    SDL_DestroyTexture(player->texture);
    free(player->rect);
    free(player);

}