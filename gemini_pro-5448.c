//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 20

int steps;
char maze[MAZE_HEIGHT][MAZE_WIDTH];
int visited[MAZE_HEIGHT][MAZE_WIDTH];

void init_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      maze[i][j] = '#';
      visited[i][j] = 0;
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_HEIGHT; i++) {
    for (int j = 0; j < MAZE_WIDTH; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

int can_move(int x, int y) {
  return (x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT && !visited[y][x]);
}

int dfs(int x, int y) {
  if (!can_move(x, y)) {
    return 0;
  }

  visited[y][x] = 1;
  steps++;

  if (x == MAZE_WIDTH - 1 && y == MAZE_HEIGHT - 1) {
    return 1;
  }

  if (dfs(x + 1, y)) {
    maze[y][x] = ' ';
    return 1;
  }

  if (dfs(x, y + 1)) {
    maze[y][x] = ' ';
    return 1;
  }

  if (dfs(x - 1, y)) {
    maze[y][x] = ' ';
    return 1;
  }

  if (dfs(x, y - 1)) {
    maze[y][x] = ' ';
    return 1;
  }

  visited[y][x] = 0;
  steps--;
  return 0;
}

int main() {
  srand(time(NULL));

  init_maze();
  dfs(0, 0);
  print_maze();
  printf("Steps: %d\n", steps);

  return 0;
}