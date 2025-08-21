//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the number of threads to use
#define NUM_THREADS 4

// Define the number of simulations to run per thread
#define SIMULATIONS_PER_THREAD 1000000

// Define the probability of an alien invasion per simulation
#define INVASION_PROBABILITY 0.000001

// Create a mutex to protect the shared variable
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Create a shared variable to store the number of alien invasions
int num_invasions = 0;

// Create a thread function that simulates alien invasions
void *simulate_invasions(void *args) {
  // Get the thread number
  int thread_num = *(int *)args;

  // Run the simulations
  for (int i = 0; i < SIMULATIONS_PER_THREAD; i++) {
    // Generate a random number
    double rand_num = (double)rand() / RAND_MAX;

    // Check if the random number is less than the invasion probability
    if (rand_num < INVASION_PROBABILITY) {
      // Increment the number of alien invasions
      pthread_mutex_lock(&mutex);
      num_invasions++;
      pthread_mutex_unlock(&mutex);
    }
  }

  // Return NULL
  return NULL;
}

// Create a main function
int main() {
  // Create an array of thread IDs
  pthread_t thread_ids[NUM_THREADS];

  // Create an array of thread numbers
  int thread_nums[NUM_THREADS];

  // Create the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    thread_nums[i] = i;
    pthread_create(&thread_ids[i], NULL, simulate_invasions, &thread_nums[i]);
  }

  // Join the threads
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(thread_ids[i], NULL);
  }

  // Print the number of alien invasions
  printf("The number of alien invasions is: %d\n", num_invasions);

  // Return 0
  return 0;
}