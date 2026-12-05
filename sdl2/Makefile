# Compiler and flags

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Iinclude
TARGET = bin/test

# Directories
SRC_DIR = src
BIN_DIR = bin

# Find all source files in src/
SRCS = $(wildcard $(SRC_DIR)/*c)
# Define object files inside bin/
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(BIN_DIR)/%.o)

# Default rule
all: $(BIN_DIR) $(TARGET)

# Create the bin directory if it doesn't exists
$(BIN_DIR):
	mkdir -p $(BIN_DIR)


bin/myGame.o: src/myGame.c
	$(CC) $(CFLAGS) -c src/myGame.c -lSDL2 -lSDL2-image -o bin/myGame.o

bin/sdl2_test.o: bin/myGame.o
	$(CC) $(CFLAGS) -c src/sdl2_test.c -lSDL2 -lSDL2-image -o bin/sdl2_test.o

# Link the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -lSDL2 -lSDL2_image -o $(TARGET)

clean:
	rm -f bin/*.o test

.PHONY: clean