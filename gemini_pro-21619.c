//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: complex
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100

int grid[SIZE][SIZE];
bool visited[SIZE][SIZE];

void init_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      grid[i][j] = 0;
      visited[i][j] = false;
    }
  }
}

void print_grid() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%d ", grid[i][j]);
    }
    printf("\n");
  }
}

void generate_maze() {
  srand(time(NULL));
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (rand() % 2 == 1) {
        grid[i][j] = 1;
      }
    }
  }
}

bool is_valid_move(int x, int y) {
  return x >= 0 && x < SIZE && y >= 0 && y < SIZE && !visited[x][y] && grid[x][y] == 0;
}

void dfs(int x, int y) {
  visited[x][y] = true;
  if (is_valid_move(x - 1, y)) {
    dfs(x - 1, y);
  }
  if (is_valid_move(x + 1, y)) {
    dfs(x + 1, y);
  }
  if (is_valid_move(x, y - 1)) {
    dfs(x, y - 1);
  }
  if (is_valid_move(x, y + 1)) {
    dfs(x, y + 1);
  }
}

bool is_percolating() {
  for (int i = 0; i < SIZE; i++) {
    if (grid[i][0] == 0) {
      dfs(i, 0);
    }
  }
  for (int i = 0; i < SIZE; i++) {
    if (visited[i][SIZE - 1]) {
      return true;
    }
  }
  return false;
}

int main() {
  init_grid();
  generate_maze();
  print_grid();
  printf("Is percolating: %s\n", is_percolating() ? "true" : "false");
  return 0;
}