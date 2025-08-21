//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_RESOURCES 5

// Mutex to protect the resources
pthread_mutex_t resources_mutex;

// Condition variable to wait for a resource to become available
pthread_cond_t resource_available_cond;

// Array of resources
int resources[NUM_RESOURCES];

// Thread function
void *thread_func(void *arg) {
  int thread_id = (int)arg;

  while (1) {
    // Acquire the mutex
    pthread_mutex_lock(&resources_mutex);

    // Wait for a resource to become available
    while (resources[thread_id] == 0) {
      pthread_cond_wait(&resource_available_cond, &resources_mutex);
    }

    // Use the resource
    printf("Thread %d is using resource %d\n", thread_id, resources[thread_id]);
    resources[thread_id] = 0;

    // Release the mutex
    pthread_mutex_unlock(&resources_mutex);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

int main() {
  // Initialize the resources
  for (int i = 0; i < NUM_RESOURCES; i++) {
    resources[i] = 1;
  }

  // Initialize the mutex and condition variable
  pthread_mutex_init(&resources_mutex, NULL);
  pthread_cond_init(&resource_available_cond, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&resources_mutex);
  pthread_cond_destroy(&resource_available_cond);

  return 0;
}