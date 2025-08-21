//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define WIDTH  80
#define HEIGHT 24

#define ALIVE  'X'
#define DEAD   '.'

char world[HEIGHT][WIDTH];

void init_world() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      world[y][x] = (rand() % 2) ? ALIVE : DEAD;
    }
  }
}

void print_world() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", world[y][x]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) continue;
      if (x + i >= 0 && x + i < WIDTH && y + j >= 0 && y + j < HEIGHT) {
        if (world[y + j][x + i] == ALIVE) count++;
      }
    }
  }
  return count;
}

void update_world() {
  char new_world[HEIGHT][WIDTH];
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = count_neighbors(x, y);
      if (world[y][x] == ALIVE) {
        if (neighbors == 2 || neighbors == 3) {
          new_world[y][x] = ALIVE;
        } else {
          new_world[y][x] = DEAD;
        }
      } else {
        if (neighbors == 3) {
          new_world[y][x] = ALIVE;
        } else {
          new_world[y][x] = DEAD;
        }
      }
    }
  }
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      world[y][x] = new_world[y][x];
    }
  }
}

int main() {
  init_world();
  print_world();
  while (1) {
    update_world();
    print_world();
    getchar();
  }
  return 0;
}