
# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -Wpedantic

# Source files
SOURCES = main.c inverted.c create.c display.c search.c update.c save.c

# Executable name
TARGET = a.out

# Default target
all: $(TARGET)

# Compile all source files
$(TARGET): $(SOURCES) inverted.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# Remove generated files
clean:
	rm -f $(TARGET)

.PHONY: all clean
