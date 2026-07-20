# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -std=c++17 `pkg-config --cflags sdl2 SDL2_image`

# Linker flags
LDFLAGS = `pkg-config --libs sdl2 SDL2_image`

# Target executable name
TARGET = game.out

# Source files
SRCS = src/*.cpp

# Build rule
all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDFLAGS)

# Clean rule
clean:
	rm -f $(TARGET)