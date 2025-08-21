//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: shape shifting
#include <stdio.h>
  #include <stdlib.h>
  #include <time.h>

  #define WIDTH 80
  #define HEIGHT 25

  typedef struct {
    int x, y;
  } point_t;

  typedef struct {
    int x, y;
    int type; // 0: empty, 1: live
  } cell_t;

  cell_t grid[WIDTH][HEIGHT];

  void init_grid() {
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        grid[i][j].x = i;
        grid[i][j].y = j;
        grid[i][j].type = 0;
      }
    }
  }

  void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        if (grid[i][j].type == 1) {
          printf("X");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }
  }

  void update_grid() {
    for (int i = 0; i < WIDTH; i++) {
      for (int j = 0; j < HEIGHT; j++) {
        int live_neighbors = 0;
        for (int x = -1; x <= 1; x++) {
          for (int y = -1; y <= 1; y++) {
            if (x == 0 && y == 0) {
              continue;
            }
            if (grid[(i + x + WIDTH) % WIDTH][(j + y + HEIGHT) % HEIGHT].type == 1) {
              live_neighbors++;
            }
          }
        }
        if (grid[i][j].type == 1 && (live_neighbors == 2 || live_neighbors == 3)) {
          // survives
        } else if (grid[i][j].type == 0 && live_neighbors == 3) {
          // becomes alive
          grid[i][j].type = 1;
        } else {
          // dies
          grid[i][j].type = 0;
        }
      }
    }
  }

  int main() {
    srand(time(NULL));
    init_grid();
    print_grid();
    for (int i = 0; i < 100; i++) {
      update_grid();
      print_grid();
      sleep(1);
    }
    return 0;
  }