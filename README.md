# snake_c++_sdl2

A Snake game written in C++ using SDL2.

## Dependencies

- C++17 compiler (g++)
- make
- pkg-config
- SDL2 (dev headers)
- SDL2_image (dev headers)

### Ubuntu / Debian
```
sudo apt install build-essential pkg-config libsdl2-dev libsdl2-image-dev
```

### Fedora / RHEL
```
sudo dnf install gcc-c++ make pkgconfig SDL2-devel SDL2_image-devel
```

### Arch Linux
```
sudo pacman -S base-devel pkgconf sdl2 sdl2_image
```

### macOS (Homebrew)
```
brew install sdl2 sdl2_image pkg-config
```

### Windows (MSYS2)
Run from the MSYS2 MinGW64 shell:
```
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-make mingw-w64-x86_64-pkg-config mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image
```

## Build

```
make
```

## Run

```
./snake.out
```
