//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 10

typedef struct {
  int x, y;
} coord_t;

typedef struct {
  coord_t pos;
  int direction;
} car_t;

int grid[GRID_SIZE][GRID_SIZE];

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%c ", grid[i][j] ? '#' : '.');
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  // Initialize grid
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }

  // Initialize cars
  car_t cars[10];
  for (int i = 0; i < 10; i++) {
    cars[i].pos.x = rand() % GRID_SIZE;
    cars[i].pos.y = rand() % GRID_SIZE;
    cars[i].direction = rand() % 4;
  }

  // Main loop
  while (1) {
    print_grid();

    // Move cars
    for (int i = 0; i < 10; i++) {
      // Check for collisions
      if (grid[cars[i].pos.x][cars[i].pos.y]) {
        cars[i].direction = (cars[i].direction + 1) % 4;
      } else {
        // Move car
        grid[cars[i].pos.x][cars[i].pos.y] = 1;
        switch (cars[i].direction) {
          case 0:
            cars[i].pos.x++;
            break;
          case 1:
            cars[i].pos.y++;
            break;
          case 2:
            cars[i].pos.x--;
            break;
          case 3:
            cars[i].pos.y--;
            break;
        }
        grid[cars[i].pos.x][cars[i].pos.y] = 0;
      }
    }

    // Sleep
    usleep(100000);
  }

  return 0;
}