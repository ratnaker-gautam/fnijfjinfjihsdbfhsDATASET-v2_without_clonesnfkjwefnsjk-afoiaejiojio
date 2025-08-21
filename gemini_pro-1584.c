//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

// Define the maximum number of bags that can be on the conveyor belt at any time
#define MAX_BAGS_ON_BELT 5

// Define the number of baggage handlers
#define NUM_BAGGAGE_HANDLERS 3

// Define the number of passengers
#define NUM_PASSENGERS 10

// Create a semaphore to control access to the conveyor belt
sem_t belt_semaphore;

// Create a semaphore to control access to the baggage claim area
sem_t claim_semaphore;

// Create a mutex to protect the shared variable 'num_bags_on_belt'
pthread_mutex_t belt_mutex;

// Create a shared variable to store the number of bags currently on the conveyor belt
int num_bags_on_belt = 0;

// Create an array to store the baggage handlers
pthread_t baggage_handlers[NUM_BAGGAGE_HANDLERS];

// Create an array to store the passengers
pthread_t passengers[NUM_PASSENGERS];

// The baggage handler thread function
void *baggage_handler(void *args) {
  while (1) {
    // Wait for a bag to be placed on the conveyor belt
    sem_wait(&belt_semaphore);

    // Lock the mutex to protect the shared variable 'num_bags_on_belt'
    pthread_mutex_lock(&belt_mutex);

    // Increment the number of bags on the conveyor belt
    num_bags_on_belt++;

    // Unlock the mutex
    pthread_mutex_unlock(&belt_mutex);

    // Simulate the time it takes to move a bag from the conveyor belt to the baggage claim area
    sleep(1);

    // Lock the mutex to protect the shared variable 'num_bags_on_belt'
    pthread_mutex_lock(&belt_mutex);

    // Decrement the number of bags on the conveyor belt
    num_bags_on_belt--;

    // Unlock the mutex
    pthread_mutex_unlock(&belt_mutex);

    // Signal that a bag has been removed from the conveyor belt
    sem_post(&claim_semaphore);
  }

  return NULL;
}

// The passenger thread function
void *passenger(void *args) {
  while (1) {
    // Simulate the time it takes for a passenger to arrive at the airport
    sleep(1);

    // Lock the mutex to protect the shared variable 'num_bags_on_belt'
    pthread_mutex_lock(&belt_mutex);

    // Wait until there is space on the conveyor belt
    while (num_bags_on_belt >= MAX_BAGS_ON_BELT) {
      pthread_mutex_unlock(&belt_mutex);
      sleep(1);
      pthread_mutex_lock(&belt_mutex);
    }

    // Place a bag on the conveyor belt
    num_bags_on_belt++;

    // Unlock the mutex
    pthread_mutex_unlock(&belt_mutex);

    // Signal that a bag has been placed on the conveyor belt
    sem_post(&belt_semaphore);

    // Wait for the bag to be moved to the baggage claim area
    sem_wait(&claim_semaphore);
  }

  return NULL;
}

int main() {
  // Initialize the semaphores
  sem_init(&belt_semaphore, 0, 0);
  sem_init(&claim_semaphore, 0, 0);

  // Initialize the mutex
  pthread_mutex_init(&belt_mutex, NULL);

  // Create the baggage handler threads
  for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
    pthread_create(&baggage_handlers[i], NULL, baggage_handler, NULL);
  }

  // Create the passenger threads
  for (int i = 0; i < NUM_PASSENGERS; i++) {
    pthread_create(&passengers[i], NULL, passenger, NULL);
  }

  // Join the threads
  for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
    pthread_join(baggage_handlers[i], NULL);
  }

  for (int i = 0; i < NUM_PASSENGERS; i++) {
    pthread_join(passengers[i], NULL);
  }

  return 0;
}