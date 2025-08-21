//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: synchronous
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20

typedef struct Cell {
  int x, y;
  int state;
} Cell;

Cell cells[ROWS][COLS];

void initialize() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      cells[r][c].x = r;
      cells[r][c].y = c;
      cells[r][c].state = 0;
    }
  }
}

void simulate() {
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      int neighbors = 0;
      for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
          if (cells[r + dr][c + dc].state == 1) {
            neighbors++;
          }
        }
      }
      if (cells[r][c].state == 1 && neighbors < 2) {
        cells[r][c].state = 0;
      } else if (cells[r][c].state == 0 && neighbors == 3) {
        cells[r][c].state = 1;
      }
    }
  }
}

int main() {
  initialize();

  for (int t = 0; t < 10; t++) {
    simulate();
  }

  return 0;
}