//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define N 1000

int grid[N][N];
int visited[N][N];
int size[N*N];

int main() {
  srand(time(NULL));
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  int cluster_count = 0;
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      if (!visited[i][j] && grid[i][j]) {
        int stack_size = 1;
        int stack[N*N];
        stack[0] = i*N + j;
        visited[i][j] = 1;
        while (stack_size) {
          int cell = stack[--stack_size];
          int r = cell / N;
          int c = cell % N;
          size[cluster_count]++;
          if (r > 0 && !visited[r-1][c] && grid[r-1][c]) {
            stack[stack_size++] = (r-1)*N + c;
            visited[r-1][c] = 1;
          }
          if (r < N-1 && !visited[r+1][c] && grid[r+1][c]) {
            stack[stack_size++] = (r+1)*N + c;
            visited[r+1][c] = 1;
          }
          if (c > 0 && !visited[r][c-1] && grid[r][c-1]) {
            stack[stack_size++] = r*N + c-1;
            visited[r][c-1] = 1;
          }
          if (c < N-1 && !visited[r][c+1] && grid[r][c+1]) {
            stack[stack_size++] = r*N + c+1;
            visited[r][c+1] = 1;
          }
        }
        cluster_count++;
      }
    }
  }

  int max_cluster_size = 0;
  for (int i = 0; i < cluster_count; i++) {
    if (size[i] > max_cluster_size) {
      max_cluster_size = size[i];
    }
  }

  printf("Maximum cluster size: %d\n", max_cluster_size);
  return 0;
}