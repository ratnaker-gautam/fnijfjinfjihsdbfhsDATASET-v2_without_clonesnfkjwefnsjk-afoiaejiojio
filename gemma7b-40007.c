//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdlib.h>
#include <time.h>

#define MAX_CELLS 100

typedef struct Cell {
  int x, y;
  int state;
} Cell;

Cell cells[MAX_CELLS];

void initialize() {
  for (int i = 0; i < MAX_CELLS; i++) {
    cells[i].x = -1;
    cells[i].y = -1;
    cells[i].state = 0;
  }
}

void simulate() {
  for (int i = 0; i < MAX_CELLS; i++) {
    int neighbors = 0;
    Cell *c = &cells[i];
    if (c->x > 0) neighbors++;
    if (c->x < MAX_CELLS - 1) neighbors++;
    if (c->y > 0) neighbors++;
    if (c->y < MAX_CELLS - 1) neighbors++;

    switch (c->state) {
      case 0:
        if (neighbors == 3) c->state = 1;
        break;
      case 1:
        if (neighbors < 2) c->state = 0;
        else if (neighbors > 3) c->state = 2;
        break;
      case 2:
        if (neighbors == 2) c->state = 1;
        else c->state = 0;
        break;
    }
  }
}

int main() {
  initialize();
  simulate();

  return 0;
}