//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10

int grid[ROWS][COLS];
int visited[ROWS][COLS];
int count = 0;

void generateGrid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      grid[i][j] = rand() % 2;
    }
  }
}

void printGrid() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

int dfs(int x, int y) {
  if (x < 0 || x >= ROWS || y < 0 || y >= COLS) {
    return 0;
  }
  if (visited[x][y] == 1) {
    return 0;
  }
  if (grid[x][y] == 0) {
    return 0;
  }
  visited[x][y] = 1;
  count++;
  dfs(x + 1, y);
  dfs(x - 1, y);
  dfs(x, y + 1);
  dfs(x, y - 1);
  return 1;
}

int main() {
  srand(time(NULL));
  generateGrid();
  printGrid();
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (visited[i][j] == 0 && grid[i][j] == 1) {
        dfs(i, j);
        printf("Cluster size: %d\n", count);
        count = 0;
      }
    }
  }
  return 0;
}