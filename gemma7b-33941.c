//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: ephemeral
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct Cell {
  int x;
  int y;
  int state;
} Cell;

Cell cells[WIDTH * HEIGHT];

void initialize() {
  srand(time(NULL));
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    cells[i].x = i % WIDTH;
    cells[i].y = i / WIDTH;
    cells[i].state = rand() % 2;
  }
}

void update() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    int neighbors = 0;
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        if (dx == 0 && dy == 0) continue;
        int x = cells[i].x + dx;
        int y = cells[i].y + dy;
        if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && cells[x * WIDTH + y].state == 1) {
          neighbors++;
        }
      }
    }

    if (cells[i].state == 0 && neighbors == 3) {
      cells[i].state = 1;
    } else if (cells[i].state == 1 && (neighbors < 2 || neighbors > 3)) {
      cells[i].state = 0;
    }
  }
}

void draw() {
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (cells[i].state == 1) {
      printf("O ");
    } else {
      printf(". ");
    }
  }
  printf("\n");
}

int main() {
  initialize();
  update();
  draw();

  return 0;
}