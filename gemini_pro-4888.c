//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GRID_WIDTH  80
#define GRID_HEIGHT 24

#define ALIVE   '*'
#define DEAD    '.'

typedef struct {
  char grid[GRID_HEIGHT][GRID_WIDTH];
  int generation;
} Life;

Life* life_new(void) {
  Life* life = malloc(sizeof(Life));
  if (life == NULL) {
    return NULL;
  }
  life->generation = 0;
  memset(life->grid, DEAD, sizeof(life->grid));
  return life;
}

void life_free(Life* life) {
  free(life);
}

void life_set(Life* life, int x, int y, char c) {
  if (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT) {
    life->grid[y][x] = c;
  }
}

char life_get(Life* life, int x, int y) {
  if (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT) {
    return life->grid[y][x];
  }
  return DEAD;
}

int life_count_neighbors(Life* life, int x, int y) {
  int count = 0;
  for (int i = -1; i <= 1; i++) {
    for (int j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      if (life_get(life, x + i, y + j) == ALIVE) {
        count++;
      }
    }
  }
  return count;
}

void life_update(Life* life) {
  char new_grid[GRID_HEIGHT][GRID_WIDTH];
  memcpy(new_grid, life->grid, sizeof(new_grid));

  for (int y = 0; y < GRID_HEIGHT; y++) {
    for (int x = 0; x < GRID_WIDTH; x++) {
      int count = life_count_neighbors(life, x, y);
      if (life_get(life, x, y) == ALIVE) {
        if (count < 2 || count > 3) {
          new_grid[y][x] = DEAD;
        }
      } else {
        if (count == 3) {
          new_grid[y][x] = ALIVE;
        }
      }
    }
  }

  memcpy(life->grid, new_grid, sizeof(life->grid));
  life->generation++;
}

void life_print(Life* life) {
  printf("Generation %d:\n", life->generation);
  for (int y = 0; y < GRID_HEIGHT; y++) {
    for (int x = 0; x < GRID_WIDTH; x++) {
      printf("%c", life->grid[y][x]);
    }
    printf("\n");
  }
}

int main(void) {
  Life* life = life_new();
  if (life == NULL) {
    fprintf(stderr, "Error: could not allocate memory for life struct\n");
    return EXIT_FAILURE;
  }

  // Set up the initial grid
  life_set(life, 20, 10, ALIVE);
  life_set(life, 21, 10, ALIVE);
  life_set(life, 22, 10, ALIVE);

  life_set(life, 10, 20, ALIVE);
  life_set(life, 11, 20, ALIVE);
  life_set(life, 12, 20, ALIVE);

  // Run the simulation
  for (int i = 0; i < 100; i++) {
    life_update(life);
    life_print(life);
  }

  life_free(life);

  return EXIT_SUCCESS;
}