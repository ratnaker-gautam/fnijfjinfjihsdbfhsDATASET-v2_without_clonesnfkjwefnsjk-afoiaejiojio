//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARS 10
#define NUM_LANES 3
#define NUM_STEPS 100

typedef struct car {
  int x;
  int y;
  int speed;
} car;

car cars[NUM_CARS];

void init_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].x = rand() % NUM_LANES;
    cars[i].y = rand() % NUM_STEPS;
    cars[i].speed = rand() % 3 + 1;
  }
}

void move_cars() {
  for (int i = 0; i < NUM_CARS; i++) {
    cars[i].y += cars[i].speed;
    if (cars[i].y >= NUM_STEPS) {
      cars[i].y = 0;
    }
  }
}

void draw_cars() {
  char grid[NUM_LANES][NUM_STEPS];
  memset(grid, ' ', sizeof(grid));

  for (int i = 0; i < NUM_CARS; i++) {
    grid[cars[i].x][cars[i].y] = 'C';
  }

  for (int i = 0; i < NUM_STEPS; i++) {
    for (int j = 0; j < NUM_LANES; j++) {
      printf("%c", grid[j][i]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_cars();

  for (int i = 0; i < NUM_STEPS; i++) {
    move_cars();
    draw_cars();
    printf("\n");
  }

  return 0;
}