//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: shocked
#include <stdbool.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Mutex to protect the shared resource
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to signal that the shared resource is available
static pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Shared resource
static int shared_resource = 0;

// Thread 1 function
void *thread_1_func(void *args) {
  while (true) {
    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Wait for the shared resource to be available
    while (shared_resource == 0) {
      pthread_cond_wait(&cond, &mutex);
    }

    // Use the shared resource
    printf("Thread 1 is using the shared resource: %d\n", shared_resource);
    shared_resource = 0;

    // Signal that the shared resource is available
    pthread_cond_signal(&cond);

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

// Thread 2 function
void *thread_2_func(void *args) {
  while (true) {
    // Acquire the mutex lock
    pthread_mutex_lock(&mutex);

    // Produce the shared resource
    shared_resource = rand() % 100;
    printf("Thread 2 has produced the shared resource: %d\n", shared_resource);

    // Signal that the shared resource is available
    pthread_cond_signal(&cond);

    // Release the mutex lock
    pthread_mutex_unlock(&mutex);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

int main() {
  // Create the two threads
  pthread_t thread_1, thread_2;
  pthread_create(&thread_1, NULL, thread_1_func, NULL);
  pthread_create(&thread_2, NULL, thread_2_func, NULL);

  // Join the two threads
  pthread_join(thread_1, NULL);
  pthread_join(thread_2, NULL);

  return 0;
}