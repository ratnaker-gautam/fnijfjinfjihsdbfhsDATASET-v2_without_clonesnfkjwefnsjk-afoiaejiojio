//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of threads that can be running concurrently.
#define MAX_THREADS 100

// Define the number of seconds that each thread will sleep for.
#define SLEEP_TIME 1

// Create a semaphore to control access to the shared data.
sem_t semaphore;

// Create an array of threads.
pthread_t threads[MAX_THREADS];

// Create an array of times.
time_t times[MAX_THREADS];

// Create a function that will be executed by each thread.
void *thread_function(void *arg) {
  // Get the thread's index.
  int index = *(int *)arg;

  // Get the current time.
  times[index] = time(NULL);

  // Sleep for a random amount of time.
  sleep(rand() % SLEEP_TIME);

  // Acquire the semaphore.
  sem_wait(&semaphore);

  // Print the thread's index and the time it traveled to.
  printf("Thread %d traveled to %s\n", index, ctime(&times[index]));

  // Release the semaphore.
  sem_post(&semaphore);

  return NULL;
}

int main() {
  // Initialize the semaphore.
  sem_init(&semaphore, 0, 1);

  // Initialize the random number generator.
  srand(time(NULL));

  // Create the threads.
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, &i);
  }

  // Join the threads.
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the semaphore.
  sem_destroy(&semaphore);

  return 0;
}