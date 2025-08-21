//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the size of the array to be searched
#define ARRAY_SIZE 1000000

// Define the number of threads to use
#define NUM_THREADS 4

// Define the structure to be used for passing arguments to the threads
typedef struct {
  int start;
  int end;
  int *array;
  int target;
  int *result;
} thread_args;

// Define the function to be executed by each thread
void *search_thread(void *args) {
  // Cast the arguments to the correct type
  thread_args *arg = (thread_args *)args;

  // Search the specified portion of the array for the target value
  for (int i = arg->start; i < arg->end; i++) {
    if (arg->array[i] == arg->target) {
      // If the target value is found, store the index in the result pointer
      *arg->result = i;
      // Break out of the loop to avoid searching the rest of the array
      break;
    }
  }

  // Return NULL to indicate that the target value was not found
  return NULL;
}

int main() {
  // Create the array to be searched
  int array[ARRAY_SIZE];
  for (int i = 0; i < ARRAY_SIZE; i++) {
    array[i] = rand() % 1000000;
  }

  // Create the target value to be searched for
  int target = rand() % 1000000;

  // Create the array to store the result
  int result = -1;

  // Create the thread arguments
  thread_args args[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    args[i].start = i * (ARRAY_SIZE / NUM_THREADS);
    args[i].end = (i + 1) * (ARRAY_SIZE / NUM_THREADS);
    args[i].array = array;
    args[i].target = target;
    args[i].result = &result;
  }

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, search_thread, (void *)&args[i]);
  }

  // Wait for the threads to finish
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the result
  if (result == -1) {
    printf("Target value not found.\n");
  } else {
    printf("Target value found at index %d.\n", result);
  }

  return 0;
}