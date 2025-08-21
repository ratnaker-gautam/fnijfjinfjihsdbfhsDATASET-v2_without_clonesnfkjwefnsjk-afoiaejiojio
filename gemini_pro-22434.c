//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50

int maze[HEIGHT][WIDTH];

void generateMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      maze[i][j] = 1;
    }
  }

  srand(time(NULL));

  int x = rand() % WIDTH;
  int y = rand() % HEIGHT;

  maze[y][x] = 0;

  int dx[] = {1, -1, 0, 0};
  int dy[] = {0, 0, 1, -1};

  while (1) {
    int nx = x + dx[rand() % 4];
    int ny = y + dy[rand() % 4];

    if (nx < 0 || nx >= WIDTH || ny < 0 || ny >= HEIGHT) {
      continue;
    }

    if (maze[ny][nx] == 1) {
      maze[ny][nx] = 0;
      maze[y][x] |= (1 << (nx - x + 1) / 2);
      maze[ny][x] |= (1 << (ny - y + 1) / 2);
      x = nx;
      y = ny;
    }
  }
}

void printMaze() {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int main() {
  generateMaze();
  printMaze();
  return 0;
}