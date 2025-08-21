//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Declare the thread function
void *thread_function(void *arg);

// Create a mutex to protect the shared variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the shared variable
int shared_variable = 0;

// Create the thread function
void *thread_function(void *arg) {
  int *num = (int *)arg;
  int i;

  // Lock the mutex to protect the shared variable
  pthread_mutex_lock(&mutex);

  // Increment the shared variable 100 times
  for (i = 0; i < 100; i++) {
    shared_variable += *num;
  }

  // Unlock the mutex to release the shared variable
  pthread_mutex_unlock(&mutex);

  return NULL;
}

// Create the main function
int main(int argc, char *argv[]) {
  // Create the threads
  pthread_t threads[10];
  int i;
  int num[10];
  
  for(i = 0; i < 10; i++){
	num[i] = i;
  }
  
  for (i = 0; i < 10; i++) {
    pthread_create(&threads[i], NULL, thread_function, &num[i]);
  }

  // Join the threads
  for (i = 0; i < 10; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the shared variable
  printf("The shared variable is %d\n", shared_variable);

  return 0;
}