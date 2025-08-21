//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: excited
// 🚀 LIFE ON A ROLL! 🚀

#include <stdio.h>
#include <stdlib.h>

#define WIDTH  100
#define HEIGHT 100

// 🎨 PAINT THE TOWN! 🎨
int grid[WIDTH][HEIGHT];

// 💻 CODE THE LIFE! 💻
void initGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (i + j) % 2;
    }
  }
}

void updateGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      int aliveNeighbors = 0;
      for (int k = -1; k <= 1; k++) {
        for (int l = -1; l <= 1; l++) {
          if (k == 0 || l == 0) continue;
          if (grid[i + k][j + l] == 1) aliveNeighbors++;
        }
      }
      if (aliveNeighbors < 2 && grid[i][j] == 1) {
        grid[i][j] = 0;
      } else if (aliveNeighbors > 3) {
        grid[i][j] = 0;
      } else {
        grid[i][j] = 1;
      }
    }
  }
}

void drawGrid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j] == 1) {
        printf("👽 ");
      } else {
        printf("💀 ");
      }
    }
    printf("\n");
  }
}

int main() {
  initGrid();
  updateGrid();
  drawGrid();
  return 0;
}