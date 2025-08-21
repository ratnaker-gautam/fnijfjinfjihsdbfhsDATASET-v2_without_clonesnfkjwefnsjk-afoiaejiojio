//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Global variables
int n; // Number of threads
int counter; // Shared counter

// Mutex lock
pthread_mutex_t lock;

// Thread function
void* thread_function(void* arg) {
  int i;

  // Acquire the lock
  pthread_mutex_lock(&lock);

  // Increment the counter
  for (i = 0; i < n; i++) {
    counter++;
  }

  // Release the lock
  pthread_mutex_unlock(&lock);

  return NULL;
}

int main() {
  int i;
  pthread_t threads[n];

  // Initialize the mutex lock
  pthread_mutex_init(&lock, NULL);

  // Create the threads
  for (i = 0; i < n; i++) {
    pthread_create(&threads[i], NULL, thread_function, NULL);
  }

  // Wait for the threads to finish
  for (i = 0; i < n; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final value of the counter
  printf("The final value of the counter is %d\n", counter);

  // Destroy the mutex lock
  pthread_mutex_destroy(&lock);

  return 0;
}