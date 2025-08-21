//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define ALIVE 'X'
#define DEAD ' '

char grid[HEIGHT][WIDTH];
int neighbor_counts[HEIGHT][WIDTH];

void init_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      grid[i][j] = rand() % 2 ? ALIVE : DEAD;
    }
  }
}

void print_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", grid[i][j]);
    }
    printf("\n");
  }
}

void update_grid() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int count = neighbor_counts[i][j];
      if (grid[i][j] == ALIVE) {
        if (count < 2 || count > 3) {
          grid[i][j] = DEAD;
        }
      } else {
        if (count == 3) {
          grid[i][j] = ALIVE;
        }
      }
    }
  }
}

void count_neighbors() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      int count = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (di == 0 && dj == 0) {
            continue;
          }
          int ni = (i + di + HEIGHT) % HEIGHT;
          int nj = (j + dj + WIDTH) % WIDTH;
          if (grid[ni][nj] == ALIVE) {
            count++;
          }
        }
      }
      neighbor_counts[i][j] = count;
    }
  }
}

int main() {
  srand(time(NULL));
  init_grid();
  while (1) {
    print_grid();
    sleep(1);
    count_neighbors();
    update_grid();
  }
  return 0;
}