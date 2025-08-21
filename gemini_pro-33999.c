//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads to create
#define NUM_THREADS 4

// Create a mutex to protect shared data
pthread_mutex_t mutex;

// Create a condition variable to signal when data is available
pthread_cond_t cond;

// Create a shared variable to store data
int shared_data = 0;

// Create a function to be executed by each thread
void *thread_function(void *arg) {
  // Get the thread ID
  int thread_id = *(int *)arg;

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Wait for data to become available
  while (shared_data == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Process the data
  printf("Thread %d: %d\n", thread_id, shared_data);

  // Return NULL to indicate that the thread has finished executing
  return NULL;
}

int main(void) {
  // Create an array of thread IDs
  pthread_t thread_ids[NUM_THREADS];

  // Create an array of thread arguments
  int thread_args[NUM_THREADS];

  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_args[i] = i;
    pthread_create(&thread_ids[i], NULL, thread_function, &thread_args[i]);
  }

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Signal that data is available
  shared_data = 1;
  pthread_cond_broadcast(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(thread_ids[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}