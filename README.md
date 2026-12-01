# So Long

*42 Lausanne project, written in C with the MiniLibX graphics library. A small 2D farming game.*

![The farmer collecting every corn cob, then driving off with the tractor](docs/gameplay.gif)

*The real game running on Linux, played by a script sending the key presses. The tractor appears once all the corn is collected.*

## In short

**The project.** A top-down game: collect everything on the map, then reach the exit, in as few moves as you can.

**What I built.** A farming version with my own sprites: a farmer picks up all the corn, then leaves with the tractor. The game reads its levels from text files and refuses the ones that can't be won.

**What I learned.**

| Topic | In practice |
|---|---|
| Graphics | opening a window, loading XPM sprites, drawing a tile grid |
| Events | reacting to the keyboard and to the window's close button |
| Parsing | reading a map file and validating it before playing |
| Algorithms | a breadth-first search to prove the level can be finished |
| Memory | one cleanup function shared by the error and exit paths |

---

## Screenshots

| Start | All the corn collected |
|---|---|
| ![Start of a level](docs/screenshot-start.png) | ![The tractor has appeared](docs/screenshot-exit.png) |

![A spiral maze level](docs/screenshot-maze.png)

*`maps/map3_valid.ber`, a spiral maze.*

---

## Levels

A level is a `.ber` text file:

| Character | Meaning |
|---|---|
| `1` | wall (hay) |
| `0` | ground |
| `P` | the farmer |
| `C` | corn to collect |
| `E` | the tractor (exit) |

```text
1111111111
1P00000C01
1000000001
100000C001
1000E00001
1111111111
```

A level must be a rectangle surrounded by walls, with exactly one `P`, exactly one `E`, at least one `C`, and no other character.

---

## Can the level be won?

![A breadth-first search spreading from the player's position](docs/bfs.svg)

Following the rules isn't enough: a corn cob could be locked behind walls. Before opening the window, the game explores the map from `P` and checks that it can reach every `C` and the `E`.

---

## Try it

The game targets **Linux with X11**.

```bash
sudo apt install build-essential libx11-dev libxext-dev libbsd-dev
make
./so_long maps/map2_valid.ber
```

Run it from the project folder, because the sprites are loaded from `./sprites/`.

| Key | Action |
|---|---|
| `W` `A` `S` `D` | move up, left, down, right |
| `ESC` or the close button | quit |

The move count is printed in the terminal.

---

## Project layout

| Files | Role |
|---|---|
| `main.c`, `init.c` | start-up, window and event hooks |
| `map_utils*.c` | reading the map |
| `check_errors*.c` | map rules |
| `bfs*.c` | reachability search |
| `movement*.c` | moving, collecting, winning |
| `render.c`, `sprites.c` | drawing |
| `free.c` | cleanup |
| `libft/`, `printf/`, `GNL/` | my earlier 42 libraries |

---

*More of my 42 projects: [Minishell](https://github.com/sedto/Minishell) · [Philosophers](https://github.com/sedto/Philo) · [Push Swap](https://github.com/sedto/PushSwap) · [C++98 modules](https://github.com/sedto/CPP-98) · [NetPractice](https://github.com/sedto/NetPratice)*
