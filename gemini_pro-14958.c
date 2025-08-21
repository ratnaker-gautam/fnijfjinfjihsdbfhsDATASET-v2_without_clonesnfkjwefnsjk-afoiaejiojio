//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/resource.h>

// Define the number of threads to create
#define NUM_THREADS 4

// Define the size of the memory block to allocate for each thread
#define MEM_BLOCK_SIZE (1024 * 1024)

// Create a mutex to protect the shared memory usage variable
pthread_mutex_t mutex;

// Create a condition variable to signal when the memory usage has changed
pthread_cond_t cond;

// Create a shared variable to store the current memory usage
unsigned long long mem_usage;

// Create a thread function that will allocate a memory block and then sleep for a random amount of time
void *thread_func(void *arg) {
  // Allocate a memory block
  char *mem_block = malloc(MEM_BLOCK_SIZE);
  if (mem_block == NULL) {
    perror("malloc");
    exit(1);
  }

  // Sleep for a random amount of time
  sleep(rand() % 10);

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Update the shared memory usage variable
  mem_usage += MEM_BLOCK_SIZE;

  // Signal the condition variable
  pthread_cond_signal(&cond);

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Free the memory block
  free(mem_block);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    if (pthread_create(&threads[i], NULL, thread_func, NULL) != 0) {
      perror("pthread_create");
      exit(1);
    }
  }

  // Wait for the threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    if (pthread_join(threads[i], NULL) != 0) {
      perror("pthread_join");
      exit(1);
    }
  }

  // Print the final memory usage
  printf("Final memory usage: %llu bytes\n", mem_usage);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}