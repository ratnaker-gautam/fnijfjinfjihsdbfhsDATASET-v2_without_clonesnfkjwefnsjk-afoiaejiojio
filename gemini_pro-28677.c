//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: visionary
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 50

int maze[WIDTH][HEIGHT];

void generate_maze() {
  int i, j;

  // Initialize the maze to all walls
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      maze[i][j] = 1;
    }
  }

  // Create the starting point
  maze[0][0] = 0;

  // Create the ending point
  maze[WIDTH - 1][HEIGHT - 1] = 0;

  // Create the maze recursively
  generate_maze_recursive(1, 1, WIDTH - 2, HEIGHT - 2);
}

void generate_maze_recursive(int x1, int y1, int x2, int y2) {
  int i, j;

  // If the area is too small, return
  if (x2 - x1 < 2 || y2 - y1 < 2) {
    return;
  }

  // Create a random path through the area
  int path_x = x1 + rand() % (x2 - x1 + 1);
  int path_y = y1 + rand() % (y2 - y1 + 1);

  // Mark the path as open
  for (i = x1; i <= x2; i++) {
    maze[i][path_y] = 0;
  }
  for (j = y1; j <= y2; j++) {
    maze[path_x][j] = 0;
  }

  // Recursively create the maze in the four quadrants
  generate_maze_recursive(x1, y1, path_x - 1, path_y - 1);
  generate_maze_recursive(path_x + 1, y1, x2, path_y - 1);
  generate_maze_recursive(x1, path_y + 1, path_x - 1, y2);
  generate_maze_recursive(path_x + 1, path_y + 1, x2, y2);
}

void print_maze() {
  int i, j;

  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (maze[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  generate_maze();
  print_maze();

  return 0;
}