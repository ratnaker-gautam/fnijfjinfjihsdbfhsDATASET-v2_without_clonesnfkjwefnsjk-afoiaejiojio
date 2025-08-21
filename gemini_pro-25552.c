//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the number of tasks
#define NUM_TASKS 100

// Define the semaphore
sem_t semaphore;

// Define the thread function
void* thread_function(void* arg) {
  // Get the task number
  int task_num = *(int*)arg;

  // Wait for the semaphore
  sem_wait(&semaphore);

  // Perform the task
  printf("Thread %d performing task %d\n", pthread_self(), task_num);
  sleep(1);

  // Signal the semaphore
  sem_post(&semaphore);

  return NULL;
}

int main() {
  // Initialize the semaphore
  sem_init(&semaphore, 0, 1);

  // Create the threads
  pthread_t threads[MAX_THREADS];
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_create(&threads[i], NULL, thread_function, (void*)&i);
  }

  // Join the threads
  for (int i = 0; i < MAX_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the semaphore
  sem_destroy(&semaphore);

  return 0;
}