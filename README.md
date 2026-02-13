# VTech Time & Fun - Banana Simulator

An x86 simulator for the **VTech Time & Fun Banana** (1981), VTech's first generation portable LCD handheld game.

## About the Original Game

The Time & Fun Banana was released in 1981 as part of VTech's Time & Fun series of LCD handheld games. Four banana peels are placed in a 2x2 grid: two on the upper walkway and two on the lower walkway. Pedestrians walk along these paths toward the peels. You control a worker on the middle walkway who can move to any of the four peel positions to cover them before a pedestrian slips. The original device has four directional buttons (upper-left, upper-right, lower-left, lower-right) to reach each peel. Each miss causes an ambulance icon to appear, and five misses ends the game.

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
| Q | Cover upper-left banana peel |
| W | Cover upper-right banana peel |
| A | Cover lower-left banana peel |
| S | Cover lower-right banana peel |
| 1 | Start Game A (easy) |
| 2 | Start Game B (hard) |
| T | Switch to clock/time mode |
| M | Toggle alarm |
| Escape | Quit |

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
