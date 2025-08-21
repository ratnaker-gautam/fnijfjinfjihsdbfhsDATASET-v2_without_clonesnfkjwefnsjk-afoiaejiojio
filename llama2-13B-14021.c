//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Retro-style Game of Life grid
struct grid {
  int cells[WIDTH][HEIGHT];
};

// Function to print the grid
void print_grid(struct grid *grid) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid->cells[i][j] == 1) {
        printf("O ");
      } else {
        printf(" . ");
      }
    }
    printf("\n");
  }
}

// Function to initialize the grid
void init_grid(struct grid *grid) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid->cells[i][j] = rand() % 2;
    }
  }
}

// Function to apply the Game of Life rules
void apply_rules(struct grid *grid) {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int alive_neighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 || l == 0) {
            continue;
          }
          if (grid->cells[i + k][j + l] == 1) {
            alive_neighbors++;
          }
        }
      }
      if (alive_neighbors == 2 || alive_neighbors == 3) {
        grid->cells[i][j] = 1;
      } else if (alive_neighbors == 0) {
        grid->cells[i][j] = 0;
      }
    }
  }
}

int main() {
  struct grid grid;
  init_grid(&grid);

  for (int i = 0; i < 100; i++) {
    apply_rules(&grid);
    print_grid(&grid);
    printf("Generation %d\n", i + 1);
  }

  return 0;
}