## Prerequisites

Install the C compiler, Make, and SDL2 development libraries:

### Ubuntu / Debian

```bash
sudo apt update && sudo apt install -y build-essential libsdl2-dev
```

## Compiling

SDL2 must be linked using the -lSDL2 flag. Example:

```bash
gcc sdl2_test.c -lSDL2
```