//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect shared data
pthread_mutex_t mutex;

// Shared data
int sum = 0;

// Recursive function to calculate the sum of numbers from 1 to n
void *sum_recursive(void *arg) {
  int n = (int)arg;
  
  // Check if the base case is reached
  if (n == 0) {
    return NULL;
  }

  // Lock the mutex to protect shared data
  pthread_mutex_lock(&mutex);

  // Add the current number to the sum
  sum += n;

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  // Create a new thread to calculate the sum of the remaining numbers
  pthread_t thread;
  pthread_create(&thread, NULL, sum_recursive, (void *)(n - 1));

  // Wait for the new thread to finish
  pthread_join(thread, NULL);

  return NULL;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create a thread to calculate the sum of numbers from 1 to 1000000
  pthread_t thread;
  pthread_create(&thread, NULL, sum_recursive, (void *)1000000);

  // Wait for the thread to finish
  pthread_join(thread, NULL);

  // Print the sum
  printf("The sum is: %d\n", sum);

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  return 0;
}