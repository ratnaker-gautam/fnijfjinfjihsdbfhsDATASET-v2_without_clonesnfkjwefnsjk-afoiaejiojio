//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CAR_COUNT 100
#define GRID_SIZE 10

typedef struct {
  int x, y;
} Position;

typedef struct {
  Position pos;
  int speed;
} Car;

Car cars[CAR_COUNT];
int grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      grid[i][j] = 0;
    }
  }
}

void init_cars() {
  for (int i = 0; i < CAR_COUNT; i++) {
    cars[i].pos.x = rand() % GRID_SIZE;
    cars[i].pos.y = rand() % GRID_SIZE;
    cars[i].speed = rand() % 10 + 1;
  }
}

void update_grid() {
  init_grid();
  for (int i = 0; i < CAR_COUNT; i++) {
    grid[cars[i].pos.x][cars[i].pos.y] = 1;
  }
}

void move_cars() {
  for (int i = 0; i < CAR_COUNT; i++) {
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;
    if (cars[i].pos.x + dx >= 0 && cars[i].pos.x + dx < GRID_SIZE) {
      cars[i].pos.x += dx;
    }
    if (cars[i].pos.y + dy >= 0 && cars[i].pos.y + dy < GRID_SIZE) {
      cars[i].pos.y += dy;
    }
  }
}

void print_grid() {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  init_cars();
  while (1) {
    update_grid();
    move_cars();
    print_grid();
  }
  return 0;
}