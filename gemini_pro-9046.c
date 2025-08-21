//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int generation;

void initialize_grid() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void print_grid() {
  int i, j;
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j] ? '*' : ' ');
    }
    printf("\n");
  }
}

int count_neighbors(int x, int y) {
  int i, j;
  int count = 0;
  for (i = -1; i <= 1; i++) {
    for (j = -1; j <= 1; j++) {
      if (i == 0 && j == 0) {
        continue;
      }
      if (grid[(x + i + HEIGHT) % HEIGHT][(y + j + WIDTH) % WIDTH]) {
        count++;
      }
    }
  }
  return count;
}

void update_grid() {
  int i, j;
  char new_grid[HEIGHT][WIDTH];
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      int neighbors = count_neighbors(i, j);
      if (grid[i][j]) {
        new_grid[i][j] = (neighbors == 2 || neighbors == 3);
      } else {
        new_grid[i][j] = (neighbors == 3);
      }
    }
  }
  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = new_grid[i][j];
    }
  }
  generation++;
}

int main() {
  srand(time(NULL));
  initialize_grid();
  while (1) {
    system("clear");
    print_grid();
    printf("Generation: %d\n", generation);
    update_grid();
    sleep(1);
  }
  return 0;
}