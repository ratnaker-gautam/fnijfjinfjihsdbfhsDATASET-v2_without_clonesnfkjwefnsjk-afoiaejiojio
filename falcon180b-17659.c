//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000000
#define NUM_THREADS 4

int data[MAX_SIZE];
int num_threads;
int thread_id;
int thread_data_start;
int thread_data_end;

void *thread_func(void *arg) {
  int i;
  for (i = thread_data_start; i < thread_data_end; i++) {
    data[i] = data[i] ^ 0x1;
  }
  return NULL;
}

int main() {
  int i;
  srand(time(NULL));
  num_threads = NUM_THREADS;
  thread_data_start = 0;
  thread_data_end = MAX_SIZE / num_threads;

  for (i = 0; i < MAX_SIZE; i++) {
    data[i] = rand() % 2;
  }

  pthread_t threads[NUM_THREADS];
  for (i = 0; i < num_threads; i++) {
    thread_id = i;
    pthread_create(&threads[i], NULL, thread_func, (void *)i);
  }

  for (i = 0; i < num_threads; i++) {
    pthread_join(threads[i], NULL);
  }

  for (i = 0; i < MAX_SIZE; i++) {
    printf("%d ", data[i]);
  }

  return 0;
}