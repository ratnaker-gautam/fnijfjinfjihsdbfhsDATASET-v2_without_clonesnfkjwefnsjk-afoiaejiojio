//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: multivariable
#include <stdlib.h>
#include <stdio.h>

int main() {
  int maze[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 1, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };
  int start_row = 1;
  int start_col = 1;
  int end_row = 8;
  int end_col = 8;
  int path[10][10];
  int i, j;
  for (i = 0; i < 10; i++) {
    for (j = 0; j < 10; j++) {
      path[i][j] = 0;
    }
  }
  path[start_row][start_col] = 1;
  int found = 0;
  while (!found) {
    for (i = 0; i < 10; i++) {
      for (j = 0; j < 10; j++) {
        if (path[i][j] == 1) {
          if (i == end_row && j == end_col) {
            found = 1;
            break;
          }
          if (i > 0 && maze[i - 1][j] == 0 && path[i - 1][j] == 0) {
            path[i - 1][j] = 1;
          }
          if (j > 0 && maze[i][j - 1] == 0 && path[i][j - 1] == 0) {
            path[i][j - 1] = 1;
          }
          if (i < 9 && maze[i + 1][j] == 0 && path[i + 1][j] == 0) {
            path[i + 1][j] = 1;
          }
          if (j < 9 && maze[i][j + 1] == 0 && path[i][j + 1] == 0) {
            path[i][j + 1] = 1;
          }
        }
      }
    }
  }
  if (found) {
    printf("Path found:\n");
    for (i = 0; i < 10; i++) {
      for (j = 0; j < 10; j++) {
        if (path[i][j] == 1) {
          printf("*");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }
  } else {
    printf("Path not found\n");
  }
  return 0;
}