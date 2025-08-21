//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10

typedef struct Cell {
  int x;
  int y;
  int state;
} Cell;

Cell cells[BOARD_SIZE][BOARD_SIZE];

void initializeBoard() {
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      cells[x][y].x = x;
      cells[x][y].y = y;
      cells[x][y].state = 0;
    }
  }
}

void generateRandomCells(int num) {
  srand(time(NULL));
  for (int i = 0; i < num; i++) {
    int x = rand() % BOARD_SIZE;
    int y = rand() % BOARD_SIZE;
    cells[x][y].state = 1;
  }
}

void calculateNextState() {
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      int neighbors = 0;
      for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
          if (x + dx >= 0 && x + dx < BOARD_SIZE && y + dy >= 0 && y + dy < BOARD_SIZE) {
            if (cells[x + dx][y + dy].state == 1) {
              neighbors++;
            }
          }
        }
      }
      if (cells[x][y].state == 1) {
        if (neighbors < 2) {
          cells[x][y].state = 0;
        } else if (neighbors > 3) {
          cells[x][y].state = 0;
        }
      } else if (neighbors == 3) {
        cells[x][y].state = 1;
      }
    }
  }
}

int main() {
  initializeBoard();
  generateRandomCells(10);
  calculateNextState();
  for (int x = 0; x < BOARD_SIZE; x++) {
    for (int y = 0; y < BOARD_SIZE; y++) {
      if (cells[x][y].state == 1) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
  return 0;
}