//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int mv[9][9];  // Possible moves for each cell

int found;  // Set to 1 when solution found

int b[9][9];  // Sudoku board

// Check if move is valid
int valid(int r, int c, int v) {
  for (int i = 0; i < 9; i++) {
    if (b[i][c] == v || b[r][i] == v)  return 0;
  }
  int sr = r / 3;
  int sc = c / 3;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (b[sr * 3 + i][sc * 3 + j] == v)  return 0;
    }
  }
  return 1;
}

// Depth-first search solver
void dfs(int r, int c) {
  if (r == 9) {
    found = 1;
    return;
  }
  if (b[r][c] != 0) {  // Skip filled cells
    if (c < 8)  dfs(r, c + 1);
    else  dfs(r + 1, 0);
    return;
  }

  for (int v = 1; v <= 9; v++) {
    if (valid(r, c, v)) {
      b[r][c] = v;
      if (c < 8)  dfs(r, c + 1);
      else  dfs(r + 1, 0);
      if (found)  return;
      b[r][c] = 0;
    }
  }
}

// Solve Sudoku
void solve() {
  found = 0;
  dfs(0, 0);
}

// Initialize moves for each cell
void init_moves() {
  for (int r = 0; r < 9; r++) {
    for (int c = 0; c < 9; c++) {
      for (int v = 1; v <= 9; v++) {
        mv[r][c] |= valid(r, c, v) << (v - 1);
      }
    }
  }
}

// Print Sudoku board
void print() {
  for (int r = 0; r < 9; r++) {
    for (int c = 0; c < 9; c++) {
      printf("%d ", b[r][c]);
    }
    printf("\n");
  }
}

// Main
int main() {
  init_moves();
  int test_cases;
  scanf("%d", &test_cases);
  while (test_cases--) {
    for (int r = 0; r < 9; r++) {
      for (int c = 0; c < 9; c++) {
        scanf("%d", &b[r][c]);
      }
    }
    solve();
    if (found) {
      printf("Solution:\n");
      print();
    }
    else {
      printf("No solution exists\n");
    }
  }
  return 0;
}