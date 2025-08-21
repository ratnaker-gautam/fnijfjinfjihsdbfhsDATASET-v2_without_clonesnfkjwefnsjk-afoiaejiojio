//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
  char grid[HEIGHT][WIDTH];
  int i, j, k, l;

  for (i = 0; i < HEIGHT; i++) {
    for (j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  while (1) {
    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        int neighbors = 0;
        for (k = -1; k <= 1; k++) {
          for (l = -1; l <= 1; l++) {
            if (k == 0 && l == 0) {
              continue;
            }
            if (grid[(i + k + HEIGHT) % HEIGHT][(j + l + WIDTH) % WIDTH]) {
              neighbors++;
            }
          }
        }
        if (grid[i][j]) {
          if (neighbors < 2 || neighbors > 3) {
            grid[i][j] = 0;
          }
        } else {
          if (neighbors == 3) {
            grid[i][j] = 1;
          }
        }
      }
    }

    for (i = 0; i < HEIGHT; i++) {
      for (j = 0; j < WIDTH; j++) {
        printf("%c", grid[i][j] ? '#' : ' ');
      }
      printf("\n");
    }

    printf("\n");
  }

  return 0;
}