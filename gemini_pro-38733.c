//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define WORLD_SIZE 20

int world[WORLD_SIZE][WORLD_SIZE];

void init_world() {
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      world[i][j] = rand() % 2;
    }
  }
}

void print_world() {
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      printf("%d", world[i][j]);
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int count = 0;
  for (int i = x - 1; i <= x + 1; i++) {
    for (int j = y - 1; j <= y + 1; j++) {
      if (i >= 0 && i < WORLD_SIZE && j >= 0 && j < WORLD_SIZE && !(i == x && j == y) && world[i][j]) {
        count++;
      }
    }
  }
  return count;
}

void update_world() {
  int new_world[WORLD_SIZE][WORLD_SIZE];
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      int neighbors = count_neighbors(i, j);
      if (world[i][j]) {
        new_world[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        new_world[i][j] = (neighbors == 3);
      }
    }
  }
  for (int i = 0; i < WORLD_SIZE; i++) {
    for (int j = 0; j < WORLD_SIZE; j++) {
      world[i][j] = new_world[i][j];
    }
  }
}

int main() {
  init_world();
  print_world();
  for (int i = 0; i < 10; i++) {
    update_world();
    print_world();
  }
  return 0;
}