//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

// Define the maximum number of threads that can be created
#define MAX_THREADS 10

// Define the structure of a thread
typedef struct {
  int id;                      // The ID of the thread
  void *(*start_routine)(void *);    // The start routine of the thread
  void *arg;                   // The argument to the start routine
} thread_t;

// Define the global variables
pthread_t threads[MAX_THREADS]; // The array of threads
bool thread_running[MAX_THREADS]; // The array of flags indicating whether each thread is running

// Define the function that will be executed by each thread
void *thread_function(void *arg) {
  // Get the thread's ID
  int id = (int)arg;

  // Set the thread's running flag to true
  thread_running[id] = true;

  // Print the thread's ID
  printf("Thread %d started\n", id);

  // Sleep for a random amount of time
  sleep(rand() % 10);

  // Set the thread's running flag to false
  thread_running[id] = false;

  // Print the thread's ID
  printf("Thread %d finished\n", id);

  // Return NULL to indicate success
  return NULL;
}

// Define the function that will create and start a thread
void create_thread(int id, void *(*start_routine)(void *), void *arg) {
  // Check if the maximum number of threads has been reached
  if (id >= MAX_THREADS) {
    printf("Error: Maximum number of threads reached\n");
    return;
  }

  // Create the thread
  pthread_create(&threads[id], NULL, start_routine, arg);

  // Start the thread
  pthread_detach(threads[id]);
}

// Define the function that will join all of the threads
void join_threads() {
  // Join each thread
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }
}

// Define the main function
int main() {
  // Create and start the threads
  for (int i = 0; i < MAX_THREADS; i++) {
    create_thread(i, thread_function, (void *)i);
  }

  // Join all of the threads
  join_threads();

  // Print the final message
  printf("All threads finished\n");

  // Return 0 to indicate success
  return 0;
}