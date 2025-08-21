//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define N 1000

int grid[N][N];

void *percolate(void *arg) {
  int i, j;
  int *seed = (int *)arg;

  srand(*seed);

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      grid[i][j] = rand() % 2;
    }
  }

  for (i = 0; i < N; i++) {
    if (grid[i][0] == 1) {
      dfs(i, 0);
    }
  }

  return NULL;
}

void dfs(int i, int j) {
  if (i < 0 || i >= N || j < 0 || j >= N || grid[i][j] == 0) {
    return;
  }

  grid[i][j] = 2;

  dfs(i+1, j);
  dfs(i-1, j);
  dfs(i, j+1);
  dfs(i, j-1);
}

int main() {
  int i, j, k;
  int seeds[10];
  pthread_t threads[10];

  for (i = 0; i < 10; i++) {
    seeds[i] = rand();
    pthread_create(&threads[i], NULL, percolate, &seeds[i]);
  }

  for (i = 0; i < 10; i++) {
    pthread_join(threads[i], NULL);
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < N; j++) {
      if (grid[i][j] == 2) {
        printf("*");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }

  return 0;
}