// Struct of the "game"
#ifndef MYGAME_H
#define MYGAME_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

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

    // Font pointer
    TTF_Font * font;
    const Uint8 * keyboard_state;
};

struct player{
    struct myGame * game; 
    SDL_Texture * texture;
    int vel;
    SDL_Rect* rect;
};

// Creating a new game
struct myGame * newGame(char * title, int width, int height);

// Function to handle errors etc
int startGame(struct myGame * game);

// Cleans memory of the game
void cleanGame(struct myGame * game);

// loads the image in the specified path as a texture in the game struct
int loadMedia(struct myGame * game, char * image_path, char * font_path, int font_size);


// Renders the text on the game
int renderTextGame(struct myGame * game, char * text, uint8_t r,uint8_t g,uint8_t b, uint8_t a, int x , int y);

// Creates a new player
struct player * create_player (struct myGame * game, char * sprite_path, int vel);

// Checks if any movement key is pressed, and if so, updates de x and y values of player.rect
void update_player(struct myGame * game, struct player * player);

// Renders the player texture in the game
void render_player(struct myGame * game, struct player * player);

// Cleans the memory used by the player
void destroy_player(struct player * player);

#endif