//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>

#define WIDTH 100
#define HEIGHT 100
#define NSTEP 100
#define NUM_SAMPLES 10

typedef struct {
  bool alive;
  int age;
} Cell;

Cell world[WIDTH][HEIGHT];
Cell world_buf[WIDTH][HEIGHT];

void print_world(void) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%s ", world[x][y].alive ? "■" : " ");
    }
    printf("\n");
  }
  printf("\n");
}

int count_alive_neighbors(int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      int neighbor_x = (x + i + WIDTH) % WIDTH;
      int neighbor_y = (y + j + HEIGHT) % HEIGHT;
      count += world[neighbor_x][neighbor_y].alive;
    }
  }
  count -= world[x][y].alive;
  return count;
}

void update_world(void) {
  memcpy(world_buf, world, sizeof(world));
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      int neighbors = count_alive_neighbors(x, y);
      if (world[x][y].alive) {
        if (neighbors < 2 || neighbors > 3) {
          world_buf[x][y].alive = false;
        } else {
          world_buf[x][y].age++;
        }
      } else {
        if (neighbors == 3) {
          world_buf[x][y].alive = true;
          world_buf[x][y].age = 1;
        }
      }
    }
  }
  memcpy(world, world_buf, sizeof(world));
}

int main() {
  srand(time(NULL));
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      world[x][y].alive = (rand() & 1) == 1;
      world[x][y].age = 0;
    }
  }

  for (int i = 0; i < NSTEP; i++) {
    printf("Step %d:\n", i);
    print_world();
    update_world();
  }

  return 0;
}