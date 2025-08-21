//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

// Define the number of baggage handlers, check-in counters, and baggage claim belts
#define NUM_HANDLERS 5
#define NUM_CHECKIN 3
#define NUM_CLAIM 4

// Define the maximum number of bags that can be on a belt at any time
#define MAX_BAGS_ON_BELT 10

// Define the maximum number of bags that can be checked in at any time
#define MAX_BAGS_TO_CHECKIN 5

// Define the maximum number of bags that can be claimed at any time
#define MAX_BAGS_TO_CLAIM 5

// Create a semaphore to control access to the baggage belts
sem_t belt_access;

// Create a semaphore to control access to the check-in counters
sem_t checkin_access;

// Create a semaphore to control access to the baggage claim belts
sem_t claim_access;

// Create a mutex to protect the shared variables
pthread_mutex_t shared_data_mutex;

// Define the shared variables
int bags_on_belt[NUM_CLAIM];
int bags_to_checkin[NUM_CHECKIN];
int bags_to_claim[NUM_CLAIM];

// Define the baggage handler thread function
void *baggage_handler(void *arg) {
  while (1) {
    // Wait for access to the baggage belts
    sem_wait(&belt_access);

    // Get a random belt number
    int belt_num = rand() % NUM_CLAIM;

    // Get the number of bags on the belt
    int num_bags = bags_on_belt[belt_num];

    // If there are bags on the belt, remove them and put them on the claim belt
    if (num_bags > 0) {
      bags_on_belt[belt_num] = 0;
      bags_to_claim[belt_num] += num_bags;
      printf("Baggage handler removed %d bags from belt %d and put them on claim belt %d\n", num_bags, belt_num, belt_num);
    }

    // Signal that the baggage belts are no longer being accessed
    sem_post(&belt_access);
  }
}

// Define the check-in agent thread function
void *check_in_agent(void *arg) {
  while (1) {
    // Wait for access to the check-in counters
    sem_wait(&checkin_access);

    // Get a random counter number
    int counter_num = rand() % NUM_CHECKIN;

    // Get the number of bags to check in
    int num_bags = rand() % MAX_BAGS_TO_CHECKIN;

    // If there are bags to check in, check them in and put them on the baggage belts
    if (num_bags > 0) {
      bags_to_checkin[counter_num] += num_bags;
      printf("Check-in agent checked in %d bags at counter %d\n", num_bags, counter_num);
    }

    // Signal that the check-in counters are no longer being accessed
    sem_post(&checkin_access);
  }
}

// Define the baggage claim agent thread function
void *baggage_claim_agent(void *arg) {
  while (1) {
    // Wait for access to the baggage claim belts
    sem_wait(&claim_access);

    // Get a random belt number
    int belt_num = rand() % NUM_CLAIM;

    // Get the number of bags to claim
    int num_bags = rand() % MAX_BAGS_TO_CLAIM;

    // If there are bags to claim, claim them and remove them from the claim belt
    if (num_bags > 0) {
      bags_to_claim[belt_num] -= num_bags;
      printf("Baggage claim agent claimed %d bags from belt %d\n", num_bags, belt_num);
    }

    // Signal that the baggage claim belts are no longer being accessed
    sem_post(&claim_access);
  }
}

// Define the main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the semaphores
  sem_init(&belt_access, 0, 1);
  sem_init(&checkin_access, 0, 1);
  sem_init(&claim_access, 0, 1);

  // Initialize the mutex
  pthread_mutex_init(&shared_data_mutex, NULL);

  // Create the baggage handler threads
  pthread_t baggage_handlers[NUM_HANDLERS];
  for (int i = 0; i < NUM_HANDLERS; i++) {
    pthread_create(&baggage_handlers[i], NULL, baggage_handler, NULL);
  }

  // Create the check-in agent threads
  pthread_t checkin_agents[NUM_CHECKIN];
  for (int i = 0; i < NUM_CHECKIN; i++) {
    pthread_create(&checkin_agents[i], NULL, check_in_agent, NULL);
  }

  // Create the baggage claim agent threads
  pthread_t baggage_claim_agents[NUM_CLAIM];
  for (int i = 0; i < NUM_CLAIM; i++) {
    pthread_create(&baggage_claim_agents[i], NULL, baggage_claim_agent, NULL);
  }

  // Join the threads
  for (int i = 0; i < NUM_HANDLERS; i++) {
    pthread_join(baggage_handlers[i], NULL);
  }
  for (int i = 0; i < NUM_CHECKIN; i++) {
    pthread_join(checkin_agents[i], NULL);
  }
  for (int i = 0; i < NUM_CLAIM; i++) {
    pthread_join(baggage_claim_agents[i], NULL);
  }

  // Destroy the semaphores
  sem_destroy(&belt_access);
  sem_destroy(&checkin_access);
  sem_destroy(&claim_access);

  // Destroy the mutex
  pthread_mutex_destroy(&shared_data_mutex);

  return 0;
}