//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

// Shared data structure
struct shared_data {
  int counter;
  pthread_mutex_t lock;
};

// Thread function
void *thread_function(void *arg) {
  struct shared_data *shared_data = (struct shared_data *)arg;

  for (int i = 0; i < NUM_ITERATIONS; i++) {
    // Acquire the lock
    pthread_mutex_lock(&shared_data->lock);

    // Increment the counter
    shared_data->counter++;

    // Release the lock
    pthread_mutex_unlock(&shared_data->lock);
  }

  return NULL;
}

int main() {
  // Initialize the shared data structure
  struct shared_data shared_data;
  shared_data.counter = 0;
  pthread_mutex_init(&shared_data.lock, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, &shared_data);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&shared_data.lock);

  // Print the final value of the counter
  printf("Final value of the counter: %d\n", shared_data.counter);

  return 0;
}