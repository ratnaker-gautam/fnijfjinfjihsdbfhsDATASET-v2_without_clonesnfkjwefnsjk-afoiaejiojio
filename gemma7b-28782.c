//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

typedef struct Cell {
  int x, y;
  int state;
} Cell;

Cell cells[MAX_SIZE][MAX_SIZE];

void initialize() {
  for (int x = 0; x < MAX_SIZE; x++) {
    for (int y = 0; y < MAX_SIZE; y++) {
      cells[x][y].x = x;
      cells[x][y].y = y;
      cells[x][y].state = 0;
    }
  }
}

void draw() {
  for (int x = 0; x < MAX_SIZE; x++) {
    for (int y = 0; y < MAX_SIZE; y++) {
      switch (cells[x][y].state) {
        case 0:
          printf(" ");
          break;
        case 1:
          printf("o");
          break;
        case 2:
          printf("+");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  initialize();

  // Simulate game of life
  for (int t = 0; t < 10; t++) {
    draw();

    // Calculate next generation
    for (int x = 0; x < MAX_SIZE; x++) {
      for (int y = 0; y < MAX_SIZE; y++) {
        int num_alive = 0;
        for (int dx = -1; dx <= 1; dx++) {
          for (int dy = -1; dy <= 1; dy++) {
            if (cells[x + dx][y + dy].state == 1) {
              num_alive++;
            }
          }
        }

        if (num_alive < 2) {
          cells[x][y].state = 0;
        } else if (num_alive == 2) {
          cells[x][y].state = 1;
        } else if (num_alive > 2) {
          cells[x][y].state = 2;
        }
      }
    }
  }

  draw();

  return 0;
}