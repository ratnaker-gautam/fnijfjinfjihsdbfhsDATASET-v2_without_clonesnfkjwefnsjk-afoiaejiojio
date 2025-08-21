//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: cheerful
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Create a cheerful message to be printed by the threads.
const char *CHEERFUL_MESSAGE = "Hooray, the world is a wonderful place!";

// Create a semaphore to control access to the shared message.
sem_t semaphore;

// Create a mutex to protect the shared message.
pthread_mutex_t mutex;

// Create a thread function that will be executed by each thread.
void *thread_function(void *arg) {
  // Lock the mutex to protect the shared message.
  pthread_mutex_lock(&mutex);

  // Get the thread ID.
  int thread_id = *(int *)arg;

  // Print the cheerful message.
  printf("Thread %d: %s\n", thread_id, CHEERFUL_MESSAGE);

  // Unlock the mutex to release the lock on the shared message.
  pthread_mutex_unlock(&mutex);

  // Signal the semaphore to indicate that the thread is finished.
  sem_post(&semaphore);

  return NULL;
}

int main() {
  // Initialize the semaphore to 0.
  sem_init(&semaphore, 0, 0);

  // Initialize the mutex.
  pthread_mutex_init(&mutex, NULL);

  // Create an array of thread IDs.
  int thread_ids[10];

  // Create 10 threads.
  for (int i = 0; i < 10; i++) {
    thread_ids[i] = i;
    pthread_t thread;
    pthread_create(&thread, NULL, thread_function, &thread_ids[i]);
  }

  // Wait for all the threads to finish.
  for (int i = 0; i < 10; i++) {
    sem_wait(&semaphore);
  }

  // Destroy the semaphore and the mutex.
  sem_destroy(&semaphore);
  pthread_mutex_destroy(&mutex);

  return 0;
}