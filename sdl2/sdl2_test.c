#include <stdio.h>
#include <SDL2/SDL.h>


struct myGame{
    SDL_Window * window;
    SDL_Renderer * renderer;

};

int start(struct myGame * game);

int main(){

    struct myGame *game  = malloc(sizeof(struct myGame));
    game->window = NULL;
    game->renderer = NULL;

    start(game);

    
    printf("Hello world!\n");
    return 0;
}


int start(struct myGame * game){
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        fprintf(stderr, "Error al inicializar SDL: %s\n", SDL_GetError());
        return 1;
    }
    return 0;
}