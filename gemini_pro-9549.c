//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 4
#define NUM_SECURITY_CHECKS 2
#define NUM_BAGGAGE_CLAIM_CONVEYORS 4

// Baggage types
typedef enum {
  REGULAR,
  FRAGILE,
  OVERWEIGHT
} BaggageType;

// Baggage struct
typedef struct {
  int id;
  BaggageType type;
  int weight;
  bool checked_in;
  bool security_checked;
  bool claimed;
} Baggage;

// Global variables
Baggage bags[NUM_BAGS];
sem_t checkin_counters[NUM_CHECKIN_COUNTERS];
sem_t security_checks[NUM_SECURITY_CHECKS];
sem_t baggage_claim_conveyors[NUM_BAGGAGE_CLAIM_CONVEYORS];

void initialize_bags() {
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i].id = i;
    bags[i].type = rand() % 3;
    bags[i].weight = rand() % 50 + 1;
    bags[i].checked_in = false;
    bags[i].security_checked = false;
    bags[i].claimed = false;
  }
}

void initialize_semaphores() {
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    sem_init(&checkin_counters[i], 0, 1);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    sem_init(&security_checks[i], 0, 1);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    sem_init(&baggage_claim_conveyors[i], 0, 1);
  }
}

void *checkin(void *arg) {
  int counter_id = *(int *)arg;

  while (true) {
    // Wait for a bag to arrive at the checkin counter
    sem_wait(&checkin_counters[counter_id]);

    // Check in the bag
    for (int i = 0; i < NUM_BAGS; i++) {
      if (!bags[i].checked_in) {
        bags[i].checked_in = true;
        printf("Bag %d checked in at counter %d\n", bags[i].id, counter_id);
        break;
      }
    }

    // Signal that the bag has been checked in
    sem_post(&security_checks[0]);
  }

  return NULL;
}

void *security_check(void *arg) {
  int check_id = *(int *)arg;

  while (true) {
    // Wait for a bag to arrive at the security check
    sem_wait(&security_checks[check_id]);

    // Security check the bag
    for (int i = 0; i < NUM_BAGS; i++) {
      if (bags[i].checked_in && !bags[i].security_checked) {
        bags[i].security_checked = true;
        printf("Bag %d passed security check %d\n", bags[i].id, check_id);
        break;
      }
    }

    // Signal that the bag has been security checked
    sem_post(&baggage_claim_conveyors[0]);
  }

  return NULL;
}

void *baggage_claim(void *arg) {
  int conveyor_id = *(int *)arg;

  while (true) {
    // Wait for a bag to arrive at the baggage claim conveyor
    sem_wait(&baggage_claim_conveyors[conveyor_id]);

    // Claim the bag
    for (int i = 0; i < NUM_BAGS; i++) {
      if (bags[i].security_checked && !bags[i].claimed) {
        bags[i].claimed = true;
        printf("Bag %d claimed on conveyor %d\n", bags[i].id, conveyor_id);
        break;
      }
    }
  }

  return NULL;
}

int main() {
  // Initialize the bags
  initialize_bags();

  // Initialize the semaphores
  initialize_semaphores();

  // Create the checkin threads
  pthread_t checkin_threads[NUM_CHECKIN_COUNTERS];
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    int *counter_id = malloc(sizeof(int));
    *counter_id = i;
    pthread_create(&checkin_threads[i], NULL, checkin, (void *)counter_id);
  }

  // Create the security check threads
  pthread_t security_check_threads[NUM_SECURITY_CHECKS];
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    int *check_id = malloc(sizeof(int));
    *check_id = i;
    pthread_create(&security_check_threads[i], NULL, security_check, (void *)check_id);
  }

  // Create the baggage claim threads
  pthread_t baggage_claim_threads[NUM_BAGGAGE_CLAIM_CONVEYORS];
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    int *conveyor_id = malloc(sizeof(int));
    *conveyor_id = i;
    pthread_create(&baggage_claim_threads[i], NULL, baggage_claim, (void *)conveyor_id);
  }

  // Join the threads
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    pthread_join(checkin_threads[i], NULL);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    pthread_join(security_check_threads[i], NULL);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
    pthread_join(baggage_claim_threads[i], NULL);
  }

  return 0;
}