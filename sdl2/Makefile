# Compiler and flags

CC = gcc
CFLAGS = -Wall -Wextra -Werror -Isrc
DEPFLAGS = -MMD -MP
LDFLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf
TARGET = bin/test

# Directories
SRC_DIR = src
BIN_DIR = bin
OBJ_DIR = obj


# Find all source files in src/
SRCS = $(wildcard $(SRC_DIR)/*.c)
# Define object files inside bin/
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# Default rule
all: $(TARGET)

# Link the executable
$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CC) $(OBJS) $(LDFLAGS) -o $(TARGET)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

# Create the bin directory if it doesn't exists
$(BIN_DIR):
	mkdir -p $@
$(OBJ_DIR):
	mkdir -p $@
clean:
	@echo "Cleaning up last build..."
	rm -rf $(BIN_DIR) $(OBJ_DIR) 

.PHONY: all clean

-include $(DEPS)