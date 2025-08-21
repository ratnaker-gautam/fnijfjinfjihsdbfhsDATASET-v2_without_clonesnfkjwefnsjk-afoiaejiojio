//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Initialize the mutex and condition variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// The shared data
int shared_data = 0;

// The thread function
void *thread_function(void *arg) {
  // Acquire the mutex
  pthread_mutex_lock(&mutex);

  // Wait for the shared data to be ready
  while (shared_data == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // The shared data is ready, so print it out
  printf("The shared data is %d\n", shared_data);

  // Release the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Create a thread
  pthread_t thread;
  pthread_create(&thread, NULL, thread_function, NULL);

  // Sleep for a while to give the thread time to run
  sleep(1);

  // Set the shared data to a non-zero value
  pthread_mutex_lock(&mutex);
  shared_data = 42;

  // Signal the condition variable to wake up the thread
  pthread_cond_signal(&cond);

  // Release the mutex
  pthread_mutex_unlock(&mutex);

  // Join the thread
  pthread_join(thread, NULL);

  return 0;
}