# So Long

A 2D top-down game built with the MiniLibX graphics library where the player navigates through a map, collects items, and finds the exit.

## 📋 Project Overview

So Long is a 42 school project that introduces fundamental graphics programming concepts. The goal is to create a simple game using the MiniLibX library where players control a character that must collect all collectibles before reaching the exit.

## 🎮 Gameplay

The player must:
1. Navigate through a maze-like map
2. Collect **all collectibles** (C)
3. Reach the **exit** (E) to win
4. Avoid walls (1) and stay within bounds

**Controls:**
- `W` or `↑` - Move up
- `A` or `←` - Move left
- `S` or `↓` - Move down
- `D` or `→` - Move right
- `ESC` - Quit game

## 🗺️ Map System

### Map Format (.ber files)

Maps are text files with `.ber` extension composed of 5 characters:
- `1` - Wall
- `0` - Empty space
- `P` - Player starting position
- `C` - Collectible
- `E` - Exit

**Example map:**
```
1111111
10000E1
1000001
100P001
1C00001
1111111
```

### Map Validation

The program performs comprehensive validation:

1. **File Validation**
   - Must have `.ber` extension
   - File must be readable

2. **Structure Validation**
   - Map must be rectangular (all lines same length)
   - Map must be surrounded by walls (`1`)

3. **Element Validation**
   - Exactly **one** player (`P`)
   - Exactly **one** exit (`E`)
   - At least **one** collectible (`C`)
   - Only valid characters (`0`, `1`, `P`, `E`, `C`)

4. **Path Validation (BFS)**
   - All collectibles must be reachable
   - Exit must be reachable
   - Uses Breadth-First Search algorithm

## 🏗️ Technical Implementation

### Architecture

The project is organized into several modules:

```
so_long/
├── main.c              # Entry point and initialization
├── init.c              # Game initialization and hooks
├── map_utils*.c        # Map parsing and initialization
├── check_errors*.c     # Map validation
├── bfs*.c              # Pathfinding algorithm
├── render.c            # Graphics rendering
├── sprites.c           # Sprite loading and management
├── movement*.c         # Player movement logic
├── free.c              # Memory management
├── utils.c             # Helper functions
└── so_long.h           # Header file with structures
```

### Core Data Structures

**Map Structure:**
```c
typedef struct s_map
{
    char    **map;           // 2D array of the map
    char    **visited;       // For BFS pathfinding
    int     width;           // Map width
    int     height;          // Map height
    int     c_total;         // Total collectibles
    int     e_total;         // Total exits
    int     c_bfs;           // Collectibles found by BFS
    int     e_bfs;           // Exits found by BFS
    int     move_count;      // Player's move counter
    t_pos   *player;         // Player position
    t_pos   *exit;           // Exit position
} t_map;
```

**Game Data:**
```c
typedef struct s_data
{
    void        *mlx;        // MLX instance
    void        *win;        // Window pointer
    t_map       *node;       // Map data
    t_sprites   *sprites;    // Game sprites
} t_data;
```

### Key Algorithms

#### 1. BFS Pathfinding (`bfs.c`)

The Breadth-First Search algorithm validates that all collectibles and the exit are reachable:

```c
void bfs(char **visited, t_map *node, t_pos start)
{
    t_queue *queue;

    // Initialize queue with starting position
    add_to_queue(queue, &rear, start.y, start.x);
    visited[start.y][start.x] = 'v';

    // Process each position
    while (front < rear)
    {
        check_curr_pos(node, queue[front].y, queue[front].x);
        process_all_dirs(node, visited, queue, info);
        front++;
    }
}
```

**Why BFS?**
- Guarantees finding the shortest path
- Explores all reachable positions systematically
- Prevents invalid maps where items are unreachable

#### 2. Sprite Rendering (`render.c`)

The rendering system draws the entire map each frame:

```c
void render_map(t_data *var, t_map *node)
{
    int y = 0;

    while (node->map[y])
    {
        int x = 0;
        while (node->map[y][x])
        {
            // Render floor tile
            mlx_put_image_to_window(var->mlx, var->win,
                var->sprites->bg, x * TILE_SIZE, y * TILE_SIZE);

            // Render map element (wall, collectible, exit, player)
            render_tile(var, node->map[y][x], x, y);
            x++;
        }
        y++;
    }
}
```

#### 3. Movement System (`movement.c`)

Player movement with collision detection:

```c
void move_up(t_data *var)
{
    int new_y = var->node->player->y - 1;
    int x = var->node->player->x;

    // Check wall collision
    if (var->node->map[new_y][x] == '1')
        return;

    // Handle exit
    if (var->node->map[new_y][x] == 'E')
        process_exit(var, new_y, x);
    else
        process_movement(var, new_y, x);

    // Display move count
    ft_printf("move count: %d\n", var->node->move_count);
}
```

## 💡 Key Challenges

### 1. **Memory Management**
**Problem:** Complex data structures with multiple allocations (map, sprites, MLX objects).

**Solution:** Implemented systematic cleanup functions in `free.c`:
- `free_map()` - Frees 2D map arrays
- `free_sprites()` - Destroys all MLX image objects
- `free_elements()` - Master cleanup function

### 2. **Map Validation with BFS**
**Problem:** Ensuring all collectibles and exit are reachable from the player's starting position.

**Solution:** Implemented BFS algorithm that:
- Creates a copy of the map to mark visited positions
- Explores all reachable tiles from the starting position
- Compares items found (`c_bfs`, `e_bfs`) with total items (`c_total`, `e_total`)

### 3. **Event-Driven Programming**
**Problem:** Handling keyboard input and window events with MLX hooks.

**Solution:** Set up multiple hook types:
```c
mlx_hook(var->win, 17, 0, close_window, var);       // Close button
mlx_hook(var->win, 2, 1L << 0, key_hook, var);      // Key press
mlx_loop_hook(var->mlx, loop_hook, var);            // Render loop
```

### 4. **Sprite Management**
**Problem:** Loading and managing multiple XPM image files efficiently.

**Solution:** Created a centralized sprite structure with error handling:
- All sprites loaded at initialization
- Proper cleanup on failure
- Consistent 32x32 tile size

### 5. **Rectangular Map Parsing**
**Problem:** Reading variable-length lines and creating a proper 2D array.

**Solution:** Two-pass approach:
1. Count lines using `get_next_line()`
2. Allocate exact memory needed
3. Parse map into 2D char array
4. Validate dimensions and content

## 📚 What I Learned

- **Graphics Programming**: Understanding pixel-based rendering, image buffering, and the MiniLibX library
- **Event-Driven Architecture**: Implementing game loops and event handlers
- **Graph Algorithms**: Applying BFS for pathfinding and reachability validation
- **Game Logic**: Movement systems, collision detection, and win conditions
- **Resource Management**: Loading, caching, and freeing graphical assets
- **Input Handling**: Processing keyboard events in real-time
- **File Parsing**: Reading and validating custom map formats
- **Modular Design**: Separating concerns (rendering, logic, validation)

## 🚀 Compilation & Usage

### Requirements

- MiniLibX library
- X11 development libraries
- GCC or compatible C compiler

### Build

```bash
make
```

This compiles:
- `libft` - Custom C library
- `ft_printf` - Custom printf implementation
- `get_next_line` - File reading utility
- `mlx` - MiniLibX graphics library
- `so_long` - Main game executable

### Running

```bash
./so_long maps/map1.ber
```

### Example Output

```
move count: 1
move count: 2
move count: 3
Congratulations! You collected all items and reached the exit!
```

## 🛠️ Technical Specifications

- **Language:** C
- **Graphics Library:** MiniLibX (MLX)
- **Norm:** 42 Coding Standard
- **Compiler:** cc with `-Wall -Wextra -Werror`
- **Allowed functions:**
  - `open`, `close`, `read`, `write`
  - `malloc`, `free`, `exit`
  - `perror`, `strerror`
  - All MiniLibX functions

## 🎯 Features Implemented

✅ **Core Requirements:**
- 2D top-down view rendering
- Smooth player movement (WASD keys)
- Collectible system
- Exit mechanism (only accessible when all collectibles are gathered)
- Move counter display
- ESC key and window close button support

✅ **Map Validation:**
- File extension check (`.ber`)
- Rectangular map validation
- Wall enclosure verification
- Element count validation (1 player, 1 exit, ≥1 collectible)
- BFS pathfinding to ensure valid paths

✅ **Graphics:**
- Custom XPM sprites for all elements
- 32x32 pixel tile-based rendering
- Proper layering (floor → entities → player)

✅ **Error Handling:**
- Invalid file format
- Missing/extra elements
- Non-rectangular maps
- Unreachable collectibles or exit
- Memory allocation failures

## 🎓 42 School Project

This project is part of the 42 school common core curriculum. It focuses on:
- Graphics programming fundamentals
- Game development basics
- Event-driven programming
- Algorithm implementation (BFS)
- Memory and resource management

---

**Author:** sedto
**School:** 42 Lausanne
**Project:** so_long
