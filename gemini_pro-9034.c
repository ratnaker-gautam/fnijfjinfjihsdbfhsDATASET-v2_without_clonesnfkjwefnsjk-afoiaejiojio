//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Define the maze dimensions
#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

// Define the maze data structure
typedef struct maze_cell {
  char value;
  int visited;
} maze_cell;

// Define the maze structure
typedef struct maze {
  maze_cell cells[MAZE_WIDTH][MAZE_HEIGHT];
  int start_x;
  int start_y;
  int end_x;
  int end_y;
} maze;

// Initialize the maze
void init_maze(maze *m) {
  // Set all cells to walls
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      m->cells[i][j].value = '*';
      m->cells[i][j].visited = 0;
    }
  }

  // Set the start and end cells
  m->start_x = 0;
  m->start_y = 0;
  m->end_x = MAZE_WIDTH - 1;
  m->end_y = MAZE_HEIGHT - 1;

  // Create a path through the maze
  m->cells[0][1].value = ' ';
  m->cells[1][1].value = ' ';
  m->cells[2][1].value = ' ';
  m->cells[2][2].value = ' ';
  m->cells[3][2].value = ' ';
  m->cells[3][3].value = ' ';
  m->cells[4][3].value = ' ';
  m->cells[4][4].value = ' ';
  m->cells[5][4].value = ' ';
  m->cells[5][5].value = ' ';
  m->cells[6][5].value = ' ';
  m->cells[6][6].value = ' ';
  m->cells[7][6].value = ' ';
  m->cells[7][7].value = ' ';
  m->cells[8][7].value = ' ';
  m->cells[8][8].value = ' ';
  m->cells[9][8].value = ' ';
  m->cells[9][9].value = ' ';
}

// Print the maze
void print_maze(maze *m) {
  for (int i = 0; i < MAZE_WIDTH; i++) {
    for (int j = 0; j < MAZE_HEIGHT; j++) {
      printf("%c", m->cells[i][j].value);
    }
    printf("\n");
  }
}

// Find a path through the maze
int find_path(maze *m, int x, int y) {
  // Check if we have reached the end of the maze
  if (x == m->end_x && y == m->end_y) {
    return 1;
  }

  // Mark the current cell as visited
  m->cells[x][y].visited = 1;

  // Try all possible moves from the current cell
  int moves[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
  for (int i = 0; i < 4; i++) {
    int new_x = x + moves[i][0];
    int new_y = y + moves[i][1];

    // Check if the move is valid
    if (new_x >= 0 && new_x < MAZE_WIDTH && new_y >= 0 && new_y < MAZE_HEIGHT && m->cells[new_x][new_y].value != '*' && m->cells[new_x][new_y].visited == 0) {
      // Try the move
      if (find_path(m, new_x, new_y)) {
        return 1;
      }
    }
  }

  // If no valid moves were found, backtrack
  m->cells[x][y].visited = 0;
  return 0;
}

int main() {
  // Create a new maze
  maze m;

  // Initialize the maze
  init_maze(&m);

  // Print the maze
  print_maze(&m);

  // Find a path through the maze
  int success = find_path(&m, m.start_x, m.start_y);

  // Print the result
  if (success) {
    printf("A path through the maze was found.\n");
  } else {
    printf("No path through the maze was found.\n");
  }

  return 0;
}