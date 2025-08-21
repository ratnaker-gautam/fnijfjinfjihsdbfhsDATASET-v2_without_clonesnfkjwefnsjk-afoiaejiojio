//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
  int x;
  int y;
} point_t;

void print_maze(int maze[WIDTH][HEIGHT]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (maze[i][j] == 1) {
        printf(" ");
      } else {
        printf("#");
      }
    }
    printf("\n");
  }
}

void generate_maze(int maze[WIDTH][HEIGHT]) {
  srand(time(NULL));

  point_t current;
  current.x = 0;
  current.y = 0;

  maze[current.x][current.y] = 1;

  while (1) {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;

    if (maze[x][y] == 1) {
      continue;
    }

    if (x == current.x || y == current.y) {
      maze[x][y] = 1;
      current.x = x;
      current.y = y;
    } else {
      int x_diff = abs(current.x - x);
      int y_diff = abs(current.y - y);

      if (x_diff < y_diff) {
        if (x > current.x) {
          maze[x][current.y] = 1;
        } else {
          maze[current.x][y] = 1;
        }
      } else {
        if (y > current.y) {
          maze[current.x][y] = 1;
        } else {
          maze[x][current.y] = 1;
        }
      }

      current.x = x;
      current.y = y;
    }

    if (current.x == WIDTH - 1 && current.y == HEIGHT - 1) {
      break;
    }
  }
}

int main() {
  int maze[WIDTH][HEIGHT];

  generate_maze(maze);
  print_maze(maze);

  return 0;
}