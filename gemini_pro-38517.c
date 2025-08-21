//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define THREAD_COUNT 4
#define MUTEX_COUNT 3

pthread_mutex_t mutexes[MUTEX_COUNT];
pthread_t threads[THREAD_COUNT];
int shared_resources[MUTEX_COUNT];

void *thread_func(void *arg) {
  int thread_id = (int) arg;
  int mutex_id;
  struct timespec sleep_time = {0, 500000000};

  while (1) {
    // Randomly choose a mutex to lock
    mutex_id = rand() % MUTEX_COUNT;
    
    // Lock the mutex
    pthread_mutex_lock(&mutexes[mutex_id]);
    
    // Sleep for a random amount of time
    nanosleep(&sleep_time, NULL);

    // Unlock the mutex
    pthread_mutex_unlock(&mutexes[mutex_id]);
  }

  return NULL;
}

int main(void) {
  int i;

  // Initialize the mutexes
  for (i = 0; i < MUTEX_COUNT; i++) {
    pthread_mutex_init(&mutexes[i], NULL);
  }

  // Create the threads
  for (i = 0; i < THREAD_COUNT; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void *) i);
  }

  // Join the threads
  for (i = 0; i < THREAD_COUNT; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutexes
  for (i = 0; i < MUTEX_COUNT; i++) {
    pthread_mutex_destroy(&mutexes[i]);
  }

  return 0;
}