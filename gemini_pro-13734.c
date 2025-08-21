//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

int main(void) {
  int maze[10][10] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
    {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };

  int path[10][10];
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      path[i][j] = 0;
    }
  }

  path[1][1] = 1;

  int found = 0;
  while (!found) {
    for (int i = 1; i < 10; i++) {
      for (int j = 1; j < 10; j++) {
        if (path[i][j] == 1) {
          if (maze[i][j + 1] == 0 && path[i][j + 1] == 0) {
            path[i][j + 1] = 1;
          }
          if (maze[i][j - 1] == 0 && path[i][j - 1] == 0) {
            path[i][j - 1] = 1;
          }
          if (maze[i + 1][j] == 0 && path[i + 1][j] == 0) {
            path[i + 1][j] = 1;
          }
          if (maze[i - 1][j] == 0 && path[i - 1][j] == 0) {
            path[i - 1][j] = 1;
          }
        }
      }
    }

    for (int i = 1; i < 10; i++) {
      for (int j = 1; j < 10; j++) {
        if (path[i][j] == 1) {
          if (i == 8 && j == 8) {
            found = 1;
            break;
          }
        }
      }
    }
  }

  if (found) {
    printf("Path found:\n");
    for (int i = 1; i < 10; i++) {
      for (int j = 1; j < 10; j++) {
        if (path[i][j] == 1) {
          printf("(%d, %d)\n", i, j);
        }
      }
    }
  } else {
    printf("No path found.\n");
  }

  return 0;
}