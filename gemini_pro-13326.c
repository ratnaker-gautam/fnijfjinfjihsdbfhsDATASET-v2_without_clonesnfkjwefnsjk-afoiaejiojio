//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define ROWS 5
#define COLS 5

int maze[ROWS][COLS] = {
  {1, 1, 1, 1, 1},
  {1, 0, 0, 0, 1},
  {1, 0, 1, 0, 1},
  {1, 0, 1, 0, 1},
  {1, 1, 1, 1, 1}
};

int visited[ROWS][COLS] = {
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0}
};

int path[ROWS][COLS] = {
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0},
  {0, 0, 0, 0, 0}
};

int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};

int find_path(int x, int y) {
  if (x == ROWS - 1 && y == COLS - 1) {
    return 1;
  }

  visited[x][y] = 1;

  for (int i = 0; i < 4; i++) {
    int nx = x + dx[i];
    int ny = y + dy[i];

    if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && maze[nx][ny] == 0 && visited[nx][ny] == 0) {
      path[nx][ny] = 1;
      if (find_path(nx, ny)) {
        return 1;
      }
      path[nx][ny] = 0;
    }
  }

  visited[x][y] = 0;

  return 0;
}

int main() {
  if (find_path(0, 0)) {
    printf("Path found:\n");
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        printf("%d ", path[i][j]);
      }
      printf("\n");
    }
  } else {
    printf("No path found\n");
  }

  return 0;
}