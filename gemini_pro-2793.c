//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: imaginative
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 10

typedef struct {
  int id;
  int *shared_data;
  pthread_mutex_t *lock;
} thread_args;

void *thread_function(void *args) {
  thread_args *arguments = (thread_args *)args;
  pthread_mutex_lock(arguments->lock);
  int sum = 0;
  for (int i = 0; i < 10000; i++) {
    sum += arguments->shared_data[i];
  }
  pthread_mutex_unlock(arguments->lock);
  return (void *)sum;
}

int main() {
  pthread_t threads[NUM_THREADS];
  thread_args args[NUM_THREADS];
  int shared_data[10000];

  for (int i = 0; i < 10000; i++) {
    shared_data[i] = rand() % 100;
  }

  pthread_mutex_t lock;
  pthread_mutex_init(&lock, NULL);

  for (int i = 0; i < NUM_THREADS; i++) {
    args[i].id = i;
    args[i].shared_data = shared_data;
    args[i].lock = &lock;
    pthread_create(&threads[i], NULL, thread_function, &args[i]);
  }

  int total_sum = 0;
  for (int i = 0; i < NUM_THREADS; i++) {
    int *result;
    pthread_join(threads[i], (void *)&result);
    total_sum += *result;
  }

  printf("The sum of the shared data is: %d\n", total_sum);
  pthread_mutex_destroy(&lock);
  return 0;
}