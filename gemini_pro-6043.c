//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: brave
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Assuming these can be tweaked for different effects
#define NUM_THREADS 4
#define NUM_ITERATIONS 1000000

// Declare the necessary mutex and condition variable
pthread_mutex_t mutex;
pthread_cond_t cond;

// Declare the global variable to be shared among threads
int shared_var = 0;

// Declare the thread function
void* thread_function(void* arg) {
  // Cast the argument to the correct type
  int tid = (int)arg;

  // Lock the mutex before accessing the shared variable
  pthread_mutex_lock(&mutex);

  // Increment the shared variable NUM_ITERATIONS times
  for (int i = 0; i < NUM_ITERATIONS; i++) {
    shared_var++;

    // If the thread is not the last one, wait for the other threads to catch up
    if (tid < NUM_THREADS - 1) {
      pthread_cond_wait(&cond, &mutex);
    }

    // If the thread is the last one, signal the other threads to continue
    else {
      pthread_cond_broadcast(&cond);
    }
  }

  // Unlock the mutex when done
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create an array of thread IDs
  pthread_t threads[NUM_THREADS];

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void*)i);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the final value of the shared variable
  printf("Final value of shared_var: %d\n", shared_var);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}