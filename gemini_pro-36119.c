//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the number of threads to create
#define NUM_THREADS 4

// Define the mutex and condition variable
pthread_mutex_t mutex;
pthread_cond_t cond;

// Define the shared variable
int shared_var = 0;

// Define the thread function
void *thread_func(void *arg) {
  // Get the thread ID
  int tid = (int)arg;

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Wait for the shared variable to be greater than 0
  while (shared_var == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Print the thread ID and the shared variable
  printf("Thread %d: %d\n", tid, shared_var);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void *)i);
  }

  // Sleep for a few seconds to give the threads a chance to run
  sleep(2);

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Increment the shared variable
  shared_var++;

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}