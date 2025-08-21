//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 40
#define PROBABILITY 0.5

int grid[WIDTH][HEIGHT];
int visited[WIDTH][HEIGHT];

void generate_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = (rand() < PROBABILITY * RAND_MAX);
    }
  }
}

void print_grid() {
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      if (grid[i][j]) {
        printf("◼");
      } else {
        printf("◻");
      }
    }
    printf("\n");
  }
}

int is_percolated() {
  for (int i = 0; i < WIDTH; i++) {
    if (visited[i][0]) {
      return 1;
    }
  }
  return 0;
}

void dfs(int x, int y) {
  if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
    return;
  }
  if (visited[x][y]) {
    return;
  }
  visited[x][y] = 1;
  if (grid[x][y]) {
    dfs(x - 1, y);
    dfs(x + 1, y);
    dfs(x, y - 1);
    dfs(x, y + 1);
  }
}

int main() {
  srand(time(NULL));
  generate_grid();
  dfs(0, 0);
  if (is_percolated()) {
    printf("Percolated!\n");
    print_grid();
  } else {
    printf("Not percolated.\n");
  }
  return 0;
}