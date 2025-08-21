//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the number of threads to create
#define NUM_THREADS 10

// Define the number of elements in the array
#define ARRAY_SIZE 1000000

// Define the mutex to protect the array
pthread_mutex_t mutex;

// Define the array of integers
int array[ARRAY_SIZE];

// Define the thread function
void *thread_function(void *arg) {
  // Get the index of the thread from the argument
  int index = (int)arg;

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Increment the element in the array at the given index
  array[index]++;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void *)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the sum of the elements in the array
  int sum = 0;
  for (int i = 0; i < ARRAY_SIZE; i++) {
    sum += array[i];
  }
  printf("The sum of the elements in the array is %d\n", sum);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  return 0;
}