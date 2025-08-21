//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAZE_SIZE 10
#define PATH_SIZE 100

char maze[MAZE_SIZE][MAZE_SIZE];
int path[PATH_SIZE];
int path_length;

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int is_valid_move(int x, int y) {
  return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && maze[x][y] != '#';
}

void add_to_path(int x, int y) {
  path[path_length++] = x * MAZE_SIZE + y;
}

int find_path(int x, int y) {
  if (!is_valid_move(x, y)) {
    return 0;
  }

  add_to_path(x, y);

  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  if (find_path(x + 1, y) || find_path(x, y + 1) || find_path(x - 1, y) || find_path(x, y - 1)) {
    return 1;
  }

  path_length--;

  return 0;
}

int main() {
  // Initialize the maze
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = '.';
    }
  }

  // Add some walls to the maze
  maze[0][1] = '#';
  maze[1][1] = '#';
  maze[2][1] = '#';
  maze[3][1] = '#';
  maze[4][1] = '#';
  maze[5][1] = '#';
  maze[6][1] = '#';
  maze[7][1] = '#';
  maze[8][1] = '#';
  maze[9][1] = '#';

  maze[1][2] = '#';
  maze[2][2] = '#';
  maze[3][2] = '#';
  maze[4][2] = '#';
  maze[5][2] = '#';
  maze[6][2] = '#';
  maze[7][2] = '#';
  maze[8][2] = '#';
  maze[9][2] = '#';

  maze[1][3] = '#';
  maze[2][3] = '#';
  maze[3][3] = '#';
  maze[4][3] = '#';
  maze[5][3] = '#';
  maze[6][3] = '#';
  maze[7][3] = '#';
  maze[8][3] = '#';
  maze[9][3] = '#';

  maze[1][4] = '#';
  maze[2][4] = '#';
  maze[3][4] = '#';
  maze[4][4] = '#';
  maze[5][4] = '#';
  maze[6][4] = '#';
  maze[7][4] = '#';
  maze[8][4] = '#';
  maze[9][4] = '#';

  maze[1][5] = '#';
  maze[2][5] = '#';
  maze[3][5] = '#';
  maze[4][5] = '#';
  maze[5][5] = '#';
  maze[6][5] = '#';
  maze[7][5] = '#';
  maze[8][5] = '#';
  maze[9][5] = '#';

  maze[1][6] = '#';
  maze[2][6] = '#';
  maze[3][6] = '#';
  maze[4][6] = '#';
  maze[5][6] = '#';
  maze[6][6] = '#';
  maze[7][6] = '#';
  maze[8][6] = '#';
  maze[9][6] = '#';

  maze[1][7] = '#';
  maze[2][7] = '#';
  maze[3][7] = '#';
  maze[4][7] = '#';
  maze[5][7] = '#';
  maze[6][7] = '#';
  maze[7][7] = '#';
  maze[8][7] = '#';
  maze[9][7] = '#';

  maze[1][8] = '#';
  maze[2][8] = '#';
  maze[3][8] = '#';
  maze[4][8] = '#';
  maze[5][8] = '#';
  maze[6][8] = '#';
  maze[7][8] = '#';
  maze[8][8] = '#';
  maze[9][8] = '#';

  maze[1][9] = '#';
  maze[2][9] = '#';
  maze[3][9] = '#';
  maze[4][9] = '#';
  maze[5][9] = '#';
  maze[6][9] = '#';
  maze[7][9] = '#';
  maze[8][9] = '#';
  maze[9][9] = '#';

  // Print the maze
  print_maze();

  // Find a path through the maze
  if (find_path(0, 0)) {
    printf("Found a path:\n");
    for (int i = 0; i < path_length; i++) {
      int x = path[i] / MAZE_SIZE;
      int y = path[i] % MAZE_SIZE;
      printf("(%d, %d)\n", x, y);
    }
  } else {
    printf("No path found\n");
  }

  return 0;
}