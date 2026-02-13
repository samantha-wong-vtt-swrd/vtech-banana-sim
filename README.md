# VTech Time & Fun - Banana Simulator

An x86 simulator for the **VTech Time & Fun Banana** (1981), VTech's first generation portable LCD handheld game.

## About the Original Game

The Time & Fun Banana was released in 1981 as part of VTech's Time & Fun series of LCD handheld games. The gameplay is similar to Nintendo's Manhole Game & Watch: you must keep pedestrians from slipping on banana peels in the streets. Each miss causes an ambulance to appear, and five misses ends the game.

- **Game A**: Easier difficulty (slower pedestrian speed)
- **Game B**: Harder difficulty (faster pedestrian speed)
- **Max Score**: 9999
- **Clock Mode**: Dual time display with melody alarm and 1/10 sec chronograph
- **Auto Clock**: Time mode activates after 30 seconds of inactivity

## Building

### Prerequisites

- CMake 3.16+
- SDL2 development libraries
- C11 compiler (GCC or Clang)

#### Install dependencies (Ubuntu/Debian)

```bash
sudo apt install cmake libsdl2-dev build-essential pkg-config
```

#### Install dependencies (macOS)

```bash
brew install cmake sdl2 pkg-config
```

### Compile

```bash
mkdir build && cd build
cmake ..
make
```

### Run

```bash
./banana_sim
```

## Controls

| Key | Action |
|-----|--------|
| Left Arrow / A | Move player left (cover left banana peel) |
| Right Arrow / D | Move player right (cover right banana peel) |
| 1 | Start Game A (easy) |
| 2 | Start Game B (hard) |
| T | Switch to clock/time mode |
| M | Toggle alarm |
| Q / Escape | Quit |

## Architecture

```
src/
  main.c    - Entry point, SDL initialization, main loop
  game.c/h  - Core game logic (pedestrians, scoring, difficulty)
  lcd.c/h   - LCD-style display rendering via SDL2
  input.c/h - Keyboard-to-button mapping
  sound.c/h - Piezo buzzer audio simulation
  clock.c/h - Clock, alarm, and chronograph
```

The simulator renders graphics in an LCD segment style faithful to the original hardware, using a green-tinted background with dark segments typical of 1980s LCD displays.

## Hardware Reference

- **Publisher**: VTech (Video Technology Limited)
- **Release Year**: 1981
- **Model**: 80-0173
- **Screen**: Single-layer LCD
- **Power**: 2x LR43 (or SR43) button cells
- **Made in**: Hong Kong

## License

MIT License
