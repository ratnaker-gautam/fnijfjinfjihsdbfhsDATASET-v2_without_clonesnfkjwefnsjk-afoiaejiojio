//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

// Structure to represent a cell in the maze
typedef struct cell {
  int x;
  int y;
  int visited;
  int path;
} cell;

// Structure to represent the maze
typedef struct maze {
  cell cells[MAZE_SIZE][MAZE_SIZE];
  int start_x;
  int start_y;
  int end_x;
  int end_y;
} maze;

// Function to initialize the maze
void init_maze(maze *m) {
  // Set all cells to unvisited
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      m->cells[i][j].visited = 0;
      m->cells[i][j].path = 0;
    }
  }

  // Set the start and end points
  m->start_x = 0;
  m->start_y = 0;
  m->end_x = MAZE_SIZE - 1;
  m->end_y = MAZE_SIZE - 1;
}

// Function to print the maze
void print_maze(maze *m) {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      if (m->cells[i][j].visited) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

// Function to find a path through the maze
int find_path(maze *m, int x, int y) {
  // Check if we have reached the end of the maze
  if (x == m->end_x && y == m->end_y) {
    return 1;
  }

  // Mark the current cell as visited
  m->cells[x][y].visited = 1;

  // Try to move in all four directions
  if (x > 0 && !m->cells[x - 1][y].visited) {
    if (find_path(m, x - 1, y)) {
      m->cells[x][y].path = 1;
      return 1;
    }
  }
  if (y > 0 && !m->cells[x][y - 1].visited) {
    if (find_path(m, x, y - 1)) {
      m->cells[x][y].path = 1;
      return 1;
    }
  }
  if (x < MAZE_SIZE - 1 && !m->cells[x + 1][y].visited) {
    if (find_path(m, x + 1, y)) {
      m->cells[x][y].path = 1;
      return 1;
    }
  }
  if (y < MAZE_SIZE - 1 && !m->cells[x][y + 1].visited) {
    if (find_path(m, x, y + 1)) {
      m->cells[x][y].path = 1;
      return 1;
    }
  }

  // No path was found, backtrack
  m->cells[x][y].visited = 0;
  return 0;
}

int main() {
  // Create a new maze
  maze m;
  init_maze(&m);

  // Find a path through the maze
  if (find_path(&m, m.start_x, m.start_y)) {
    // Print the maze with the path marked
    print_maze(&m);
  } else {
    printf("No path found\n");
  }

  return 0;
}