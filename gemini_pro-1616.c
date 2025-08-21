//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: romantic
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define NUM_THREADS 2

// Mutex to protect the shared data
pthread_mutex_t mutex;

// Condition variable to signal when the shared data is ready
pthread_cond_t cond;

// Shared data
int data = 0;

// Thread function
void *thread_function(void *arg) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Wait for the condition variable to be signaled
  while (data == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Do something with the shared data
  printf("I got the data: %d\n", data);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, NULL);
  }

  // Set the shared data and signal the condition variable
  data = 42;
  pthread_cond_signal(&cond);

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}