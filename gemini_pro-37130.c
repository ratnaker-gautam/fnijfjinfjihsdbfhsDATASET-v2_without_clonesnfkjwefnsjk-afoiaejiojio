//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// Define the number of threads
#define NUM_THREADS 4

// Define the buffer size
#define BUFFER_SIZE 10

// Define the mutex
pthread_mutex_t mutex;

// Define the condition variable
pthread_cond_t cond_var;

// Define the buffer
char buffer[BUFFER_SIZE];

// Define the index of the next character to be produced
int prod_idx = 0;

// Define the index of the next character to be consumed
int cons_idx = 0;

// Define the number of characters produced
int num_produced = 0;

// Define the number of characters consumed
int num_consumed = 0;

// Thread function for producer
void *producer(void *arg) {
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there is space in the buffer
    while (num_produced == BUFFER_SIZE) {
      pthread_cond_wait(&cond_var, &mutex);
    }

    // Produce a character
    buffer[prod_idx] = 'a' + rand() % 26;

    // Increment the index of the next character to be produced
    prod_idx = (prod_idx + 1) % BUFFER_SIZE;

    // Increment the number of characters produced
    num_produced++;

    // Signal that there is a character in the buffer
    pthread_cond_signal(&cond_var);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

// Thread function for consumer
void *consumer(void *arg) {
  while (1) {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait until there is a character in the buffer
    while (num_consumed == num_produced) {
      pthread_cond_wait(&cond_var, &mutex);
    }

    // Consume a character
    char c = buffer[cons_idx];

    // Increment the index of the next character to be consumed
    cons_idx = (cons_idx + 1) % BUFFER_SIZE;

    // Increment the number of characters consumed
    num_consumed++;

    // Signal that there is space in the buffer
    pthread_cond_signal(&cond_var);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Print the character
    printf("%c", c);
  }

  return NULL;
}

int main() {
  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Initialize the condition variable
  pthread_cond_init(&cond_var, NULL);

  // Create the threads
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    if (i % 2 == 0) {
      pthread_create(&threads[i], NULL, producer, NULL);
    } else {
      pthread_create(&threads[i], NULL, consumer, NULL);
    }
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Destroy the condition variable
  pthread_cond_destroy(&cond_var);

  return 0;
}