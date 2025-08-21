//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define ARRAY_SIZE 1000000

// The array to be sorted
int array[ARRAY_SIZE];

// The number of elements in the array
int array_size;

// The number of threads that have finished sorting
int finished_threads;

// Mutex to protect the finished_threads variable
pthread_mutex_t finished_threads_mutex;

// Condition variable to wait for all threads to finish sorting
pthread_cond_t finished_threads_cond;

// Thread function
void *thread_func(void *arg) {
  // Get the thread's index
  int index = (int)arg;

  // Sort the portion of the array assigned to this thread
  for (int i = index * ARRAY_SIZE / NUM_THREADS; i < (index + 1) * ARRAY_SIZE / NUM_THREADS; i++) {
    for (int j = i + 1; j < (index + 1) * ARRAY_SIZE / NUM_THREADS; j++) {
      if (array[i] > array[j]) {
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
      }
    }
  }

  // Increment the number of finished threads
  pthread_mutex_lock(&finished_threads_mutex);
  finished_threads++;
  pthread_mutex_unlock(&finished_threads_mutex);

  // Signal the condition variable if all threads have finished sorting
  if (finished_threads == NUM_THREADS) {
    pthread_cond_signal(&finished_threads_cond);
  }

  return NULL;
}

// Main function
int main() {
  // Initialize the array with random numbers
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000000;
  }

  // Initialize the finished_threads variable and mutex
  finished_threads = 0;
  pthread_mutex_init(&finished_threads_mutex, NULL);

  // Initialize the condition variable
  pthread_cond_init(&finished_threads_cond, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void *)i);
  }

  // Wait for all threads to finish sorting
  pthread_cond_wait(&finished_threads_cond, &finished_threads_mutex);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&finished_threads_mutex);
  pthread_cond_destroy(&finished_threads_cond);

  // Print the sorted array
  for (int i = 0; i < ARRAY_SIZE; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");

  return 0;
}