//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10

int maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];

void generate_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = rand() % 2;
      visited[i][j] = 0;
    }
  }
}

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int find_route(int x, int y) {
  if (x < 0 || x >= MAZE_SIZE || y < 0 || y >= MAZE_SIZE) {
    return 0;
  }
  if (visited[x][y]) {
    return 0;
  }
  if (maze[x][y] == 1) {
    return 0;
  }
  visited[x][y] = 1;
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }
  return find_route(x + 1, y) || find_route(x - 1, y) || find_route(x, y + 1) || find_route(x, y - 1);
}

int main() {
  srand(time(NULL));
  generate_maze();
  print_maze();
  if (find_route(0, 0)) {
    printf("Found a route!\n");
  } else {
    printf("No route found.\n");
  }
  return 0;
}