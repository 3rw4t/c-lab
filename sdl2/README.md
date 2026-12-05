## Prerequisites

Install the C compiler, Make, and SDL2 development libraries:

### Ubuntu / Debian

```bash
sudo apt update && sudo apt install -y build-essential libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev
```

## Including the libs

Add the following includes at the start of the proyect:


```C
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

```


## Compiling SDL2 files

SDL2 must be linked using the -lSDL2 flag. Example:

```bash
gcc sdl2_test.c -lSDL2
```

If the project uses images, it must also link SDL2_image using the -lSDL2_image flag:

```bash
gcc sdl2_test.c -lSDL2 -lSDL2_image
```

Same goes for ttf:

```bash
gcc sdl2_test.c -lSDL2 -lSDL2_image -lSDL2_ttf
```
