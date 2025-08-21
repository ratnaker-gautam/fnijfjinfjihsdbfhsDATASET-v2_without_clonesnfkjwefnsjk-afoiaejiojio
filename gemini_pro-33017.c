//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: complex
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 10

// Mutex to protect shared data
pthread_mutex_t mutex;

// Shared data
int shared_data = 0;

// Thread function
void *thread_function(void *arg) {
  int *thread_id = (int *)arg;

  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Update the shared data
  shared_data += *thread_id;

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  // Sleep for a random amount of time
  usleep(rand() % 1000000);

  return NULL;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void *)&i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Print the shared data
  printf("Shared data: %d\n", shared_data);

  return 0;
}