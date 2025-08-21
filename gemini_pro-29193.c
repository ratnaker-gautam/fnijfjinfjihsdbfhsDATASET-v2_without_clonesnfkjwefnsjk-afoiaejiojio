//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

int grid[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = 0;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '#' : ' ');
    }
    printf("\n");
  }
}

void create_invaders(int num) {
  for (int i = 0; i < num; i++) {
    int x = rand() % WIDTH;
    int y = rand() % (HEIGHT / 2);
    grid[y][x] = 1;
  }
}

void move_invaders() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (grid[i][j]) {
        if (j < WIDTH - 1) {
          grid[i][j] = 0;
          grid[i][j + 1] = 1;
        } else {
          grid[i][j] = 0;
          grid[i][0] = 1;
        }
      }
    }
  }
}

int main() {
  srand(time(NULL));

  init_grid();
  create_invaders(10);

  while (1) {
    print_grid();
    move_invaders();
    usleep(100000);
  }

  return 0;
}