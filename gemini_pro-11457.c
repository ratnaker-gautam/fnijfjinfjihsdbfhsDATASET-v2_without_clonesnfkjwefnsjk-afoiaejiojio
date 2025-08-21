//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdbool.h>

#define NUM_THREADS 4

// Shared data structure
typedef struct {
  int value;
  pthread_mutex_t lock;
} shared_data;

// Thread function
void *thread_function(void *arg) {
  shared_data *data = (shared_data *)arg;

  // Acquire the lock
  pthread_mutex_lock(&data->lock);

  // Modify the shared data
  data->value++;

  // Release the lock
  pthread_mutex_unlock(&data->lock);

  return NULL;
}

int main() {
  // Initialize the shared data structure
  shared_data data;
  data.value = 0;
  pthread_mutex_init(&data.lock, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, &data);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final value of the shared data
  printf("The final value of the shared data is: %d\n", data.value);

  // Destroy the mutex
  pthread_mutex_destroy(&data.lock);

  return 0;
}