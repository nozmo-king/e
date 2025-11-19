# Makefile for 'e' blockchain

CC = gcc
CFLAGS = -Wall -Wextra -O2 -Isrc
LDFLAGS = -lssl -lcrypto

# Source files
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/block.c $(SRC_DIR)/transaction.c $(SRC_DIR)/pow.c $(SRC_DIR)/utils.c
OBJECTS = $(SOURCES:.c=.o)

# Target executable
TARGET = e_blockchain

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(OBJECTS)
	@echo "Linking $(TARGET)..."
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files
%.o: %.c
	@echo "Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	@echo "Cleaning..."
	rm -f $(OBJECTS) $(TARGET)
	@echo "Clean complete!"

# Run the program
run: $(TARGET)
	./$(TARGET)

# Rebuild from scratch
rebuild: clean all

# Test target (placeholder)
test:
	@echo "Tests not yet implemented"

.PHONY: all clean run rebuild test
