//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 9

typedef struct Cell {
  int row, col, value;
  struct Cell* next;
} Cell;

Cell* createCell(int r, int c, int v) {
  Cell* cell = (Cell*)malloc(sizeof(Cell));
  cell->row = r;
  cell->col = c;
  cell->value = v;
  cell->next = NULL;
  return cell;
}

void solveSudoku(Cell* head) {
  if (head == NULL) {
    return;
  }

  int** grid = (int**)malloc(MAX_SIZE * sizeof(int*));
  for (int i = 0; i < MAX_SIZE; i++) {
    grid[i] = (int*)malloc(MAX_SIZE * sizeof(int));
  }

  for (Cell* cell = head; cell; cell = cell->next) {
    grid[cell->row][cell->col] = cell->value;
  }

  int isValid(int r, int c) {
    for (int i = 0; i < MAX_SIZE; i++) {
      if (grid[r][i] == grid[r][c] || grid[i][c] == grid[r][c]) {
        return 0;
      }
    }
    return 1;
  }

  for (int r = 0; r < MAX_SIZE; r++) {
    for (int c = 0; c < MAX_SIZE; c++) {
      if (grid[r][c] == 0 && isValid(r, c)) {
        for (int v = 1; v <= MAX_SIZE; v++) {
          if (grid[r][c] == v) {
            grid[r][c] = v;
            solveSudoku(head);
            grid[r][c] = 0;
          }
        }
      }
    }
  }

  free(grid);
}

int main() {
  Cell* head = createCell(0, 0, 5);
  head->next = createCell(2, 2, 3);
  head->next->next = createCell(4, 4, 2);

  solveSudoku(head);

  return 0;
}