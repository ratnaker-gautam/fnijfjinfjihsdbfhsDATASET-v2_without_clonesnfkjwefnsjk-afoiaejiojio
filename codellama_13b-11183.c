//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  int value;
  Position position;
} Cell;

void printMaze(Cell cells[WIDTH][HEIGHT]) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c ", cells[x][y].value == 1 ? 'X' : ' ');
    }
    printf("\n");
  }
}

void generateMaze(Cell cells[WIDTH][HEIGHT]) {
  srand(time(NULL));

  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    cells[i % WIDTH][i / WIDTH].value = rand() % 2;
  }
}

void markCell(Cell cells[WIDTH][HEIGHT], Position position) {
  cells[position.x][position.y].value = 1;
}

void unmarkCell(Cell cells[WIDTH][HEIGHT], Position position) {
  cells[position.x][position.y].value = 0;
}

void markNeighboringCells(Cell cells[WIDTH][HEIGHT], Position position) {
  int x = position.x;
  int y = position.y;

  if (x > 0 && cells[x - 1][y].value == 0) {
    markCell(cells, (Position) {x - 1, y});
  }
  if (x < WIDTH - 1 && cells[x + 1][y].value == 0) {
    markCell(cells, (Position) {x + 1, y});
  }
  if (y > 0 && cells[x][y - 1].value == 0) {
    markCell(cells, (Position) {x, y - 1});
  }
  if (y < HEIGHT - 1 && cells[x][y + 1].value == 0) {
    markCell(cells, (Position) {x, y + 1});
  }
}

void unmarkNeighboringCells(Cell cells[WIDTH][HEIGHT], Position position) {
  int x = position.x;
  int y = position.y;

  if (x > 0 && cells[x - 1][y].value == 1) {
    unmarkCell(cells, (Position) {x - 1, y});
  }
  if (x < WIDTH - 1 && cells[x + 1][y].value == 1) {
    unmarkCell(cells, (Position) {x + 1, y});
  }
  if (y > 0 && cells[x][y - 1].value == 1) {
    unmarkCell(cells, (Position) {x, y - 1});
  }
  if (y < HEIGHT - 1 && cells[x][y + 1].value == 1) {
    unmarkCell(cells, (Position) {x, y + 1});
  }
}

int main() {
  Cell cells[WIDTH][HEIGHT];
  generateMaze(cells);

  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;
  markCell(cells, (Position) {x, y});

  while (1) {
    Position position = (Position) {x, y};
    markNeighboringCells(cells, position);

    unmarkCell(cells, position);
    unmarkNeighboringCells(cells, position);

    int numMarkedCells = 0;
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (cells[x][y].value == 1) {
          numMarkedCells++;
        }
      }
    }

    if (numMarkedCells == WIDTH * HEIGHT) {
      break;
    }

    x = rand() % WIDTH;
    y = rand() % HEIGHT;
    markCell(cells, (Position) {x, y});
  }

  printMaze(cells);

  return 0;
}