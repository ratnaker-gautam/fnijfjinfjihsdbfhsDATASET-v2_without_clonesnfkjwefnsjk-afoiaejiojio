//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: unmistakable
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

// Unique Threading Library Implementation
typedef struct {
  int thread_id;
  pthread_mutex_t mutex;
  pthread_cond_t cond;
  int data;
} thread_data_t;

void* thread_func(void* arg) {
  thread_data_t* data = (thread_data_t*)arg;

  // Acquire the mutex lock
  pthread_mutex_lock(&data->mutex);

  while (data->data == 0) {
    // Wait for the condition variable to be signalled
    pthread_cond_wait(&data->cond, &data->mutex);
  }

  // The condition variable has been signalled, so the data is now available
  printf("Thread %d: acquired data %d\n", data->thread_id, data->data);

  // Release the mutex lock
  pthread_mutex_unlock(&data->mutex);

  return NULL;
}

int main() {
  // Create the thread data structures
  thread_data_t data[4];
  for (int i = 0; i < 4; i++) {
    data[i].thread_id = i;
    pthread_mutex_init(&data[i].mutex, NULL);
    pthread_cond_init(&data[i].cond, NULL);
    data[i].data = 0;
  }

  // Create the threads
  pthread_t threads[4];
  for (int i = 0; i < 4; i++) {
    pthread_create(&threads[i], NULL, thread_func, &data[i]);
  }

  // Wait for all the threads to complete
  for (int i = 0; i < 4; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the thread data structures
  for (int i = 0; i < 4; i++) {
    pthread_mutex_destroy(&data[i].mutex);
    pthread_cond_destroy(&data[i].cond);
  }

  return 0;
}