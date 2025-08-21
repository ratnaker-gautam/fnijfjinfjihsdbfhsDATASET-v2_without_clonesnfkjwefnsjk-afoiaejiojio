//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100
#define M 100
#define WALL 1
#define SPACE 0

int maze[N][M];
int visited[N][M];
int row, col;

void print_maze(int maze[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      if (maze[i][j] == WALL) {
        printf("*");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void generate_maze(int maze[N][M]) {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
      maze[i][j] = SPACE;
    }
  }
  row = rand() % N;
  col = rand() % M;
  maze[row][col] = WALL;
  visited[row][col] = 1;

  while (1) {
    int i = rand() % N;
    int j = rand() % M;
    if (maze[i][j] == WALL && !visited[i][j]) {
      visited[i][j] = 1;
      int k = rand() % 4;
      if (k == 0 && i > 0 && maze[i-1][j] == SPACE) {
        maze[i-1][j] = WALL;
      } else if (k == 1 && i < N-1 && maze[i+1][j] == SPACE) {
        maze[i+1][j] = WALL;
      } else if (k == 2 && j > 0 && maze[i][j-1] == SPACE) {
        maze[i][j-1] = WALL;
      } else if (k == 3 && j < M-1 && maze[i][j+1] == SPACE) {
        maze[i][j+1] = WALL;
      }
    }
    if (row == i && col == j) {
      break;
    }
  }
}

int main() {
  srand(time(0));
  generate_maze(maze);
  print_maze(maze);
  return 0;
}