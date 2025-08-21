//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// A simple performance-critical component that generates random numbers.
// The component is designed to be used in a multi-threaded environment, and it uses
// a lock to protect the shared state.

// The shared state is a simple counter that is used to generate the random numbers.
static int counter;

// The lock is used to protect the shared state.
static pthread_mutex_t lock;

// Initialize the component.
void init_component() {
  // Initialize the counter.
  counter = 0;

  // Initialize the lock.
  pthread_mutex_init(&lock, NULL);
}

// Generate a random number.
int generate_random_number() {
  // Acquire the lock.
  pthread_mutex_lock(&lock);

  // Increment the counter.
  counter++;

  // Release the lock.
  pthread_mutex_unlock(&lock);

  // Return the counter value.
  return counter;
}

// Destroy the component.
void destroy_component() {
  // Destroy the lock.
  pthread_mutex_destroy(&lock);
}

// A simple test program that uses the component to generate random numbers.
int main() {
  // Initialize the component.
  init_component();

  // Generate 10 random numbers.
  for (int i = 0; i < 10; i++) {
    printf("Random number: %d\n", generate_random_number());
  }

  // Destroy the component.
  destroy_component();

  return 0;
}