//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

// Define the number of bodies in the simulation
#define NUM_BODIES 100

// Define the gravitational constant
#define G 6.674e-11

// Define the time step for the simulation
#define DT 0.01

// Define the size of the simulation box
#define BOX_SIZE 100.0

// Define the mass of each body
#define MASS 1.0

// Define the initial positions and velocities of the bodies
double positions[NUM_BODIES][3];
double velocities[NUM_BODIES][3];

// Define the mutex for the simulation
pthread_mutex_t mutex;

// Define the thread function
void *thread_func(void *arg) {
  // Get the body index
  int index = *(int *)arg;

  // Lock the mutex
  pthread_mutex_lock(&mutex);

  // Update the body's position and velocity
  for (int i = 0; i < 3; i++) {
    positions[index][i] += velocities[index][i] * DT;
    velocities[index][i] += G * MASS / pow(positions[index][i], 2) * DT;
  }

  // Unlock the mutex
  pthread_mutex_unlock(&mutex);

  return NULL;
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the positions and velocities of the bodies
  for (int i = 0; i < NUM_BODIES; i++) {
    for (int j = 0; j < 3; j++) {
      positions[i][j] = (double)rand() / RAND_MAX * BOX_SIZE;
      velocities[i][j] = (double)rand() / RAND_MAX * 10.0;
    }
  }

  // Initialize the mutex
  pthread_mutex_init(&mutex, NULL);

  // Create the threads
  pthread_t threads[NUM_BODIES];
  for (int i = 0; i < NUM_BODIES; i++) {
    pthread_create(&threads[i], NULL, thread_func, (void *)&i);
  }

  // Join the threads
  for (int i = 0; i < NUM_BODIES; i++) {
    pthread_join(threads[i], NULL);
  }

  // Destroy the mutex
  pthread_mutex_destroy(&mutex);

  // Print the final positions of the bodies
  for (int i = 0; i < NUM_BODIES; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%f ", positions[i][j]);
    }
    printf("\n");
  }

  return 0;
}