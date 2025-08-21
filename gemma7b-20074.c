//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 9

typedef struct Knight {
  int x, y, move;
} Knight;

Knight knights[MAX][MAX];

void initializeKnights() {
  for (int r = 0; r < MAX; r++) {
    for (int c = 0; c < MAX; c++) {
      knights[r][c].x = -1;
      knights[r][c].y = -1;
      knights[r][c].move = 0;
    }
  }
}

int solveSudoku(int sudoku[MAX][MAX]) {
  initializeKnights();

  for (int r = 0; r < MAX; r++) {
    for (int c = 0; c < MAX; c++) {
      if (sudoku[r][c] != 0) {
        knights[r][c].x = sudoku[r][c] - 1;
        knights[r][c].y = r;
      }
    }
  }

  int moves = 0;
  for (int r = 0; r < MAX; r++) {
    for (int c = 0; c < MAX; c++) {
      if (knights[r][c].x == -1) {
        for (int d = 0; d < MAX; d++) {
          if (sudoku[knights[r][c].y][d] == 0 && knights[r][c].move == 0) {
            knights[r][c].x = d;
            knights[r][c].move = 1;
            moves++;
            if (solveSudoku(sudoku) == 1) {
              return 1;
            } else {
              knights[r][c].x = -1;
              knights[r][c].move = 0;
            }
          }
        }
      }
    }
  }

  return 0;
}

int main() {
  int sudoku[MAX][MAX] = {{5, 3, 0, 0, 7, 0, 0, 0, 0},
    {6, 0, 0, 1, 9, 5, 0, 0, 0},
    {0, 9, 8, 0, 0, 0, 0, 0, 0},
    {8, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}};

  if (solveSudoku(sudoku) == 1) {
    printf("SOLUTION:\n");
    for (int r = 0; r < MAX; r++) {
      for (int c = 0; c < MAX; c++) {
        printf("%d ", sudoku[r][c]);
      }
      printf("\n");
    }
  } else {
    printf("No solution found.\n");
  }

  return 0;
}