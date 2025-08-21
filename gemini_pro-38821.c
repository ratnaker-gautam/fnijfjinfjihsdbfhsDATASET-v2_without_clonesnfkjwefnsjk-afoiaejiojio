//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// The philosopher's table, a circular buffer.
int table[5];

// The philosopher's mutex locks.
pthread_mutex_t locks[5];

// The philosopher's thinking function.
void *philosopher(void *arg) {
  int i = (int)arg;
  while (1) {
    // Think for a while.
    sleep(rand() % 5);

    // Try to pick up the left fork.
    pthread_mutex_lock(&locks[i]);

    // Try to pick up the right fork.
    pthread_mutex_lock(&locks[(i + 1) % 5]);

    // Eat for a while.
    sleep(rand() % 5);

    // Put down the right fork.
    pthread_mutex_unlock(&locks[(i + 1) % 5]);

    // Put down the left fork.
    pthread_mutex_unlock(&locks[i]);
  }
}

int main() {
  // Initialize the table.
  for (int i = 0; i < 5; i++) {
    table[i] = 1;
  }

  // Initialize the mutex locks.
  for (int i = 0; i < 5; i++) {
    pthread_mutex_init(&locks[i], NULL);
  }

  // Create the philosopher threads.
  pthread_t threads[5];
  for (int i = 0; i < 5; i++) {
    pthread_create(&threads[i], NULL, philosopher, (void *)i);
  }

  // Join the philosopher threads.
  for (int i = 0; i < 5; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex locks.
  for (int i = 0; i < 5; i++) {
    pthread_mutex_destroy(&locks[i]);
  }

  return 0;
}