//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Create a mutex to protect shared data
pthread_mutex_t mutex;

// Create a condition variable to signal when shared data is ready
pthread_cond_t cond;

// Shared data
int data = 0;

// Thread function that produces data
void *producer(void *arg) {
  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Produce data
  data++;

  // Signal that data is ready
  pthread_cond_signal(&cond);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

// Thread function that consumes data
void *consumer(void *arg) {
  // Acquire the mutex lock
  pthread_mutex_lock(&mutex);

  // Wait for data to be ready
  while (data == 0) {
    pthread_cond_wait(&cond, &mutex);
  }

  // Consume data
  printf("Consumed data: %d\n", data);

  // Release the mutex lock
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the mutex and condition variable
  pthread_mutex_init(&mutex, NULL);
  pthread_cond_init(&cond, NULL);

  // Create the producer thread
  pthread_t producer_thread;
  pthread_create(&producer_thread, NULL, producer, NULL);

  // Create the consumer thread
  pthread_t consumer_thread;
  pthread_create(&consumer_thread, NULL, consumer, NULL);

  // Join the threads
  pthread_join(producer_thread, NULL);
  pthread_join(consumer_thread, NULL);

  // Destroy the mutex and condition variable
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond);

  return 0;
}