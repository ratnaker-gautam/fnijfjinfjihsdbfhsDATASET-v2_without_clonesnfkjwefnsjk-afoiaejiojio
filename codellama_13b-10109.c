//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define N 10

typedef struct {
  int x;
  int y;
} Point;

bool isValid(Point point) {
  return point.x >= 0 && point.x < N && point.y >= 0 && point.y < N;
}

void generateMaze(Point start, Point end) {
  int maze[N][N];
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      maze[i][j] = 0;
    }
  }

  maze[start.x][start.y] = 1;
  maze[end.x][end.y] = 2;

  bool found = false;
  while (!found) {
    Point current = start;
    while (current.x != end.x || current.y != end.y) {
      int x = rand() % 3 - 1;
      int y = rand() % 3 - 1;
      Point next = {current.x + x, current.y + y};
      if (isValid(next) && maze[next.x][next.y] == 0) {
        maze[next.x][next.y] = 1;
        current = next;
      }
    }
    found = true;
  }

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (maze[i][j] == 1) {
        printf(".");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int main() {
  srand(time(NULL));
  Point start = {0, 0};
  Point end = {N - 1, N - 1};
  generateMaze(start, end);
  return 0;
}