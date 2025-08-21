//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

// Defines the size of the maze
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Defines the different types of cells in the maze
typedef enum {
  WALL,
  OPEN,
  VISITED,
  PATH
} CellType;

// Represents the maze as a 2D array of cells
CellType maze[MAZE_WIDTH][MAZE_HEIGHT] = {
  { WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL },
  { WALL, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, WALL },
  { WALL, OPEN, WALL, WALL, WALL, WALL, WALL, WALL, OPEN, WALL },
  { WALL, OPEN, OPEN, OPEN, OPEN, WALL, OPEN, OPEN, OPEN, WALL },
  { WALL, WALL, WALL, WALL, OPEN, OPEN, OPEN, WALL, OPEN, WALL },
  { WALL, OPEN, OPEN, OPEN, OPEN, WALL, OPEN, OPEN, OPEN, WALL },
  { WALL, OPEN, WALL, WALL, WALL, WALL, WALL, WALL, OPEN, WALL },
  { WALL, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, OPEN, WALL },
  { WALL, OPEN, WALL, WALL, WALL, WALL, WALL, WALL, OPEN, WALL },
  { WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL }
};

// Check if the cell is not a wall
bool is_not_wall(CellType cell) {
  return cell != WALL;
}

// Check if the cell is open
bool is_open(CellType cell) {
  return cell == OPEN;
}

// Check if the cell is visited
bool is_visited(CellType cell) {
  return cell == VISITED;
}

// Check if the cell is part of the path
bool is_path(CellType cell) {
  return cell == PATH;
}

// Find the starting position of the maze
void find_start(int *start_x, int *start_y) {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      if (maze[x][y] == OPEN) {
        *start_x = x;
        *start_y = y;
        return;
      }
    }
  }

  assert(0 && "No starting position found");
}

// Find the ending position of the maze
void find_end(int *end_x, int *end_y) {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      if (maze[x][y] == OPEN && (x == MAZE_WIDTH - 1 || y == MAZE_HEIGHT - 1)) {
        *end_x = x;
        *end_y = y;
        return;
      }
    }
  }

  assert(0 && "No ending position found");
}

// Solve the maze using a depth-first search
bool solve_maze(int x, int y, int end_x, int end_y) {
  // Check if we have reached the end of the maze
  if (x == end_x && y == end_y) {
    return true;
  }

  // Check if the current cell is not a wall
  if (is_not_wall(maze[x][y])) {
    // Mark the current cell as visited
    maze[x][y] = VISITED;

    // Try to solve the maze from the north
    if (y > 0 && is_open(maze[x][y - 1])) {
      if (solve_maze(x, y - 1, end_x, end_y)) {
        maze[x][y] = PATH;
        return true;
      }
    }

    // Try to solve the maze from the east
    if (x < MAZE_WIDTH - 1 && is_open(maze[x + 1][y])) {
      if (solve_maze(x + 1, y, end_x, end_y)) {
        maze[x][y] = PATH;
        return true;
      }
    }

    // Try to solve the maze from the south
    if (y < MAZE_HEIGHT - 1 && is_open(maze[x][y + 1])) {
      if (solve_maze(x, y + 1, end_x, end_y)) {
        maze[x][y] = PATH;
        return true;
      }
    }

    // Try to solve the maze from the west
    if (x > 0 && is_open(maze[x - 1][y])) {
      if (solve_maze(x - 1, y, end_x, end_y)) {
        maze[x][y] = PATH;
        return true;
      }
    }

    // If we can't solve the maze from any direction, mark the current cell as a dead end
    maze[x][y] = VISITED;
  }

  return false;
}

// Print the solved maze
void print_maze() {
  for (int y = 0; y < MAZE_HEIGHT; y++) {
    for (int x = 0; x < MAZE_WIDTH; x++) {
      switch (maze[x][y]) {
        case WALL:
          printf(".");
          break;
        case OPEN:
          printf(" ");
          break;
        case VISITED:
          printf("o");
          break;
        case PATH:
          printf("*");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  // Find the starting and ending positions of the maze
  int start_x, start_y;
  int end_x, end_y;
  find_start(&start_x, &start_y);
  find_end(&end_x, &end_y);

  // Solve the maze
  solve_maze(start_x, start_y, end_x, end_y);

  // Print the solved maze
  print_maze();

  return 0;
}