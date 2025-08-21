//GEMINI-pro DATASET v1.0 Category: Matrix operations ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <semaphore.h>

#define N 1000
#define M 1000
#define K 1000

int a[N][M], b[M][K], c[N][K];
sem_t mutex;

void* multiply(void* arg) {
  int i, j, k;
  int row = *(int*)arg;
  for (j = 0; j < K; j++) {
    sem_wait(&mutex);
    c[row][j] = 0;
    for (k = 0; k < M; k++) {
      c[row][j] += a[row][k] * b[k][j];
    }
    sem_post(&mutex);
  }
  return NULL;
}

int main() {
  int i, j;
  for (i = 0; i < N; i++) {
    for (j = 0; j < M; j++) {
      a[i][j] = rand() % 10;
    }
  }
  for (i = 0; i < M; i++) {
    for (j = 0; j < K; j++) {
      b[i][j] = rand() % 10;
    }
  }

  sem_init(&mutex, 0, 1);

  pthread_t threads[N];
  for (i = 0; i < N; i++) {
    int* arg = malloc(sizeof(int));
    *arg = i;
    pthread_create(&threads[i], NULL, multiply, (void*)arg);
  }

  for (i = 0; i < N; i++) {
    pthread_join(threads[i], NULL);
  }

  for (i = 0; i < N; i++) {
    for (j = 0; j < K; j++) {
      printf("%d ", c[i][j]);
    }
    printf("\n");
  }

  sem_destroy(&mutex);
  return 0;
}