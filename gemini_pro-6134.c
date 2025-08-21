//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 10

int maze[MAZE_HEIGHT][MAZE_WIDTH];

void printMaze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

void generateMaze() {
  srand(time(NULL));

  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = '#';
    }
  }

  int x = rand() % MAZE_WIDTH;
  int y = rand() % MAZE_HEIGHT;

  maze[y][x] = ' ';

  int dx[] = {0, 1, 0, -1};
  int dy[] = {-1, 0, 1, 0};

  while (1) {
    int nx = x + dx[rand() % 4];
    int ny = y + dy[rand() % 4];

    if (nx >= 0 && nx < MAZE_WIDTH && ny >= 0 && ny < MAZE_HEIGHT && maze[ny][nx] == '#') {
      maze[ny][nx] = ' ';
      maze[(ny + y) / 2][(nx + x) / 2] = ' ';
      x = nx;
      y = ny;
    } else {
      return;
    }
  }
}

int main() {
  generateMaze();
  printMaze();
  return 0;
}