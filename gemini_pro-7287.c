//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads to create
#define NUM_THREADS 10

// Define the number of iterations per thread
#define NUM_ITERATIONS 1000000

// Create a mutex to protect the shared variable
pthread_mutex_t mutex;

// Create a shared variable to store the sum of the numbers
int sum = 0;

// Create a thread function
void *thread_function(void *arg) {
  // Get the thread number
  int thread_num = (int)arg;

  // Calculate the sum of the numbers for this thread
  int local_sum = 0;
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    local_sum += i;
  }

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Add the local sum to the shared sum
  sum += local_sum;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the sum of the numbers
  printf("The sum of the numbers is: %d\n", sum);

  return 0;
}