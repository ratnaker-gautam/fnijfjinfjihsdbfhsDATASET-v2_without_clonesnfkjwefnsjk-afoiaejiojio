//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Constant definitions
#define NUM_DICE 1000
#define NUM_THREADS 10

// Thread data structure
typedef struct {
  int start;
  int end;
  int *results;
} thread_data_t;

// Function to roll a single die
int roll_die() {
  return (rand() % 6) + 1;
}

// Function to roll a specified number of dice
void *roll_dice(void *arg) {
  thread_data_t *data = (thread_data_t *)arg;

  // Roll the dice and store the results in the provided array
  for (int i = data->start; i < data->end; i++) {
    data->results[i] = roll_die();
  }

  return NULL;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create an array to store the results of the dice rolls
  int results[NUM_DICE];

  // Create an array of thread data structures
  thread_data_t thread_data[NUM_THREADS];

  // Create a thread pool
  pthread_t threads[NUM_THREADS];

  // Divide the work among the threads
  int chunk_size = NUM_DICE / NUM_THREADS;
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_data[i].start = i * chunk_size;
    thread_data[i].end = (i + 1) * chunk_size;
    thread_data[i].results = results;
  }

  // Create and start the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, roll_dice, &thread_data[i]);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the results
  for (int i = 0; i < NUM_DICE; i++) {
    printf("Die %d: %d\n", i + 1, results[i]);
  }

  return 0;
}