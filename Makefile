# Makefile for Airline Reservation System

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# Target executable
TARGET = airline_system

# Source files (all in one file for this implementation)
SRCS = main.cpp

# Object files
OBJS = $(SRCS:.cpp=.o)

# Default target
all: build

# Build target
build: $(TARGET)
	@echo "Build complete! Executable: $(TARGET)"

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile source files to object files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the application
run: build
	@echo "Starting Airline Reservation System..."
	@./$(TARGET)

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	@rm -f $(OBJS) $(TARGET) airline_data.txt
	@echo "Clean complete!"

# Help target
help:
	@echo "Airline Reservation System - Makefile Commands"
	@echo "================================================"
	@echo "make build    - Compile the project"
	@echo "make run      - Build and run the application"
	@echo "make clean    - Remove build artifacts"
	@echo "make help     - Display this help message"

# Phony targets
.PHONY: all build run clean help