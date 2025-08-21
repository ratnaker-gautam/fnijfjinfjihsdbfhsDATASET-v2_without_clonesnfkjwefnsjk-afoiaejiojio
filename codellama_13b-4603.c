//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100

int maze[N][N];
int visited[N][N];

void generate_maze(int x, int y) {
  if (x < 0 || x >= N || y < 0 || y >= N) return;
  if (visited[x][y]) return;

  visited[x][y] = 1;

  int dir = rand() % 4;
  switch (dir) {
    case 0:
      generate_maze(x-1, y);
      break;
    case 1:
      generate_maze(x+1, y);
      break;
    case 2:
      generate_maze(x, y-1);
      break;
    case 3:
      generate_maze(x, y+1);
      break;
  }

  maze[x][y] = dir;
}

int main() {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      visited[i][j] = 0;
      maze[i][j] = 0;
    }
  }

  generate_maze(rand() % N, rand() % N);

  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (visited[i][j]) {
        printf("%d ", maze[i][j]);
      } else {
        printf("0 ");
      }
    }
    printf("\n");
  }

  return 0;
}