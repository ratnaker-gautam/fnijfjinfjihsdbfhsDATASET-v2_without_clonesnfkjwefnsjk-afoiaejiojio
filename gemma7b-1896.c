//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_CELLS 256

typedef struct Cell {
  int x, y;
  int state;
} Cell;

Cell cells[MAX_CELLS];

void initialize_game() {
  for (int i = 0; i < MAX_CELLS; i++) {
    cells[i].x = -1;
    cells[i].y = -1;
    cells[i].state = 0;
  }
}

void set_cell(int x, int y, int state) {
  cells[x * MAX_CELLS + y].state = state;
}

int get_cell(int x, int y) {
  return cells[x * MAX_CELLS + y].state;
}

void simulate_game() {
  for (int i = 0; i < MAX_CELLS; i++) {
    int state = get_cell(cells[i].x, cells[i].y);
    int neighbors = 0;
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        if (dx == 0 && dy == 0) continue;
        if (get_cell(cells[i].x + dx, cells[i].y + dy) == 1) neighbors++;
      }
    }
    if (state == 0 && neighbors >= 3) set_cell(cells[i].x, cells[i].y, 1);
    else if (state == 1 && neighbors < 2) set_cell(cells[i].x, cells[i].y, 0);
  }
}

int main() {
  initialize_game();
  set_cell(10, 10, 1);
  set_cell(11, 10, 1);
  set_cell(12, 10, 1);
  simulate_game();
  for (int i = 0; i < MAX_CELLS; i++) {
    if (cells[i].state == 1) printf("%d, %d - alive\n", cells[i].x, cells[i].y);
  }
  return 0;
}