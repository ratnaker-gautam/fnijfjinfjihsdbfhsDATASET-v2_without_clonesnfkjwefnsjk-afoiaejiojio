//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Dennis Ritchie
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N 10

typedef struct {
  int i;
  int j;
  int sum;
} thread_data;

void *thread_func(void *arg) {
  thread_data *data = (thread_data *)arg;

  for (int i = data->i; i <= data->j; i++) {
    data->sum += i;
  }

  return NULL;
}

int main() {
  // Create a thread pool
  pthread_t threads[N];

  // Create data for each thread
  thread_data data[N];

  // Initialize thread data
  for (int i = 0; i < N; i++) {
    data[i].i = i * 1000;
    data[i].j = (i + 1) * 1000 - 1;
    data[i].sum = 0;
  }

  // Create threads
  for (int i = 0; i < N; i++) {
    if (pthread_create(&threads[i], NULL, thread_func, (void *)&data[i])) {
      perror("pthread_create");
      exit(1);
    }
  }

  // Wait for all threads to finish
  for (int i = 0; i < N; i++) {
    if (pthread_join(threads[i], NULL)) {
      perror("pthread_join");
      exit(1);
    }
  }

  // Sum the results from each thread
  int sum = 0;
  for (int i = 0; i < N; i++) {
    sum += data[i].sum;
  }

  // Print the final sum
  printf("The final sum is: %d\n", sum);

  exit(0);
}