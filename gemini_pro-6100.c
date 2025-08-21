//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: high level of detail
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Number of threads to create
#define NUM_THREADS 5

// A mutex to protect the shared variable
pthread_mutex_t mutex;

// The shared variable
int shared_variable = 0;

// A function that each thread will run
void *thread_function(void *arg) {
  int i;

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Increment the shared variable
  for (i = 0; i < 1000000; i++) {
    shared_variable++;
  }

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  int i;
  pthread_t threads[NUM_THREADS];

  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, NULL);
  }

  // Join the threads
  for (i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final value of the shared variable
  printf("Final value of shared variable: %d\n", shared_variable);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  return 0;
}