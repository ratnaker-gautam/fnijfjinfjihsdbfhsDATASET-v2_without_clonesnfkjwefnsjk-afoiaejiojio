//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10
#define NUM_RUNS 1000

int maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];
int shortest_path;

void print_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      printf("%d ", maze[i][j]);
    }
    printf("\n");
  }
}

int find_shortest_path(int x, int y) {
  if (x == MAZE_SIZE - 1 && y == MAZE_SIZE - 1) {
    return 1;
  }

  if (visited[x][y] == 1) {
    return 0;
  }

  visited[x][y] = 1;

  int count = 0;
  if (maze[x + 1][y] == 0) {
    count += find_shortest_path(x + 1, y);
  }
  if (maze[x - 1][y] == 0) {
    count += find_shortest_path(x - 1, y);
  }
  if (maze[x][y + 1] == 0) {
    count += find_shortest_path(x, y + 1);
  }
  if (maze[x][y - 1] == 0) {
    count += find_shortest_path(x, y - 1);
  }

  visited[x][y] = 0;

  return count;
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = rand() % 2;
    }
  }

  printf("Maze:\n");
  print_maze();

  int total_paths = 0;

  for (int i = 0; i < NUM_RUNS; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      for (int k = 0; k < MAZE_SIZE; k++) {
        visited[j][k] = 0;
      }
    }

    int count = find_shortest_path(0, 0);
    total_paths += count;
  }

  double average_paths = (double)total_paths / NUM_RUNS;

  printf("Average number of paths: %.2f\n", average_paths);

  return 0;
}