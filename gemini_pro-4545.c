//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 24
#define NEIGHBORS 8

int world[WIDTH][HEIGHT];
int nextworld[WIDTH][HEIGHT];

void init_world() {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      world[i][j] = rand() % 2;
    }
  }
}

int count_neighbors(int x, int y) {
  int i, j, count = 0;
  for (i = x - 1; i <= x + 1; i++) {
    for (j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < WIDTH && j >= 0 && j < HEIGHT && (i != x || j != y)) {
        count += world[i][j];
      }
    }
  }
  return count;
}

void update_world() {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      int neighbors = count_neighbors(i, j);
      if (world[i][j]) {
        if (neighbors < 2 || neighbors > 3) {
          nextworld[i][j] = 0;
        } else {
          nextworld[i][j] = 1;
        }
      } else {
        if (neighbors == 3) {
          nextworld[i][j] = 1;
        } else {
          nextworld[i][j] = 0;
        }
      }
    }
  }
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      world[i][j] = nextworld[i][j];
    }
  }
}

void print_world() {
  int i, j;
  for (i = 0; i < WIDTH; i++) {
    for (j = 0; j < HEIGHT; j++) {
      if (world[i][j]) {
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
  init_world();
  while (1) {
    print_world();
    update_world();
    usleep(20);
  }
  return 0;
}