//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define the number of threads to use
#define NUM_THREADS 4

// Define the number of iterations per thread
#define NUM_ITERATIONS 1000000

// Define the shared variable
int shared_variable = 0;

// Define the mutex
pthread_mutex_t mutex;

// Thread function
void *thread_function(void *arg) {
  // Get the thread ID
  int thread_id = (int)arg;

  // Iterate over the number of iterations
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Increment the shared variable
    shared_variable++;

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
  }

  // Return NULL
  return NULL;
}

// Main function
int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Print the shared variable
  printf("Shared variable: %d\n", shared_variable);

  // Return 0
  return 0;
}