//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Create a mutex to protect the shared variable
pthread_mutex_t mutex;

// Create a condition variable to signal when the shared variable is ready
pthread_cond_t cond;

// Create the shared variable
int shared_variable = 0;

// Create a thread function that will increment the shared variable
void *increment_thread(void *arg) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Increment the shared variable
  shared_variable++;

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

// Create a thread function that will decrement the shared variable
void *decrement_thread(void *arg) {
  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Decrement the shared variable
  shared_variable--;

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Initialize the condition variable
  pthread_cond_init(&cond, NULL);

  // Create the threads
  pthread_t increment_thread_id;
  pthread_t decrement_thread_id;
  pthread_create(&increment_thread_id, NULL, increment_thread, NULL);
  pthread_create(&decrement_thread_id, NULL, decrement_thread, NULL);

  // Join the threads
  pthread_join(increment_thread_id, NULL);
  pthread_join(decrement_thread_id, NULL);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Destroy the condition variable
  pthread_cond_destroy(&cond);

  // Print the final value of the shared variable
  printf("The final value of the shared variable is %d\n", shared_variable);

  return 0;
}