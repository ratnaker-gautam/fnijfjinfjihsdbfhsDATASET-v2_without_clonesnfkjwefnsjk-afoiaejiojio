//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 10

// Global data structure shared by all threads
struct shared_data {
  int value;
  pthread_mutex_t mutex;
};

// Function to be executed by each thread
void *thread_func(void *arg) {
  struct shared_data *data = (struct shared_data *)arg;

  // Acquire the lock on the shared data
  pthread_mutex_lock(&data->mutex);

  // Perform bitwise operations on the shared data
  // In this example, we are performing a bitwise OR operation
  data->value |= 1 << ((int)pthread_self() % 32);

  // Release the lock on the shared data
  pthread_mutex_unlock(&data->mutex);

  return NULL;
}

int main() {
  pthread_t threads[NUM_THREADS];
  struct shared_data data;

  // Initialize the shared data
  data.value = 0;
  pthread_mutex_init(&data.mutex, NULL);

  // Create NUM_THREADS threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, &data);
  }

  // Join all threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final value of the shared data
  printf("Final value of shared data: %d\n", data.value);

  return 0;
}