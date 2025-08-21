//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100
#define WALL '#'
#define START 'S'
#define END 'E'

int maze[MAX_SIZE][MAX_SIZE];
int visited[MAX_SIZE][MAX_SIZE];
int path[MAX_SIZE][MAX_SIZE];

void print_maze() {
  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      printf("%c", maze[i][j]);
    }
    printf("\n");
  }
}

void generate_maze() {
  srand(time(NULL));

  for (int i = 0; i < MAX_SIZE; i++) {
    for (int j = 0; j < MAX_SIZE; j++) {
      maze[i][j] = rand() % 2 == 0 ? WALL : ' ';
    }
  }

  maze[0][0] = START;
  maze[MAX_SIZE - 1][MAX_SIZE - 1] = END;
}

int is_valid(int x, int y) {
  return x >= 0 && x < MAX_SIZE && y >= 0 && y < MAX_SIZE && maze[x][y] != WALL && !visited[x][y];
}

void dfs(int x, int y) {
  if (!is_valid(x, y)) {
    return;
  }

  visited[x][y] = 1;

  if (maze[x][y] == END) {
    path[x][y] = 1;
    return;
  }

  path[x][y] = 1;

  dfs(x + 1, y);
  dfs(x - 1, y);
  dfs(x, y + 1);
  dfs(x, y - 1);

  path[x][y] = 0;
}

int main() {
  generate_maze();
  print_maze();

  dfs(0, 0);

  printf("\n");
  print_maze();

  return 0;
}