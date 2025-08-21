//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: asynchronous
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// Mutex to protect the shared data
pthread_mutex_t mutex;

// Semaphore to signal when the shared data is ready
sem_t data_ready;

// Shared data
int shared_data = 0;

// Thread function
void *thread_function(void *arg) {
  // Wait for the shared data to be ready
  sem_wait(&data_ready);

  // Lock the mutex to protect the shared data
  pthread_mutex_lock(&mutex);

  // Increment the shared data
  shared_data++;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the semaphore
  sem_init(&data_ready, 0, 0);

  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the thread
  pthread_t thread;
  pthread_create(&thread, NULL, thread_function, NULL);

  // Sleep for a while to allow the thread to run
  sleep(1);

  // Signal that the shared data is ready
  sem_post(&data_ready);

  // Join the thread
  pthread_join(thread, NULL);

  // Print the shared data
  printf("Shared data: %d\n", shared_data);

  // Destroy the semaphore
  sem_destroy(&data_ready);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  return 0;
}