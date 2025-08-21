//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGS 10
#define NUM_CHECKIN_COUNTERS 2
#define NUM_SECURITY_CHECKS 2
#define NUM_BAGGAGE_CLAIM_BELTS 2

// Baggage struct
typedef struct {
  int id;
  bool checked_in;
  bool security_checked;
  bool claimed;
} baggage_t;

// Shared variables
baggage_t bags[NUM_BAGS];
sem_t checkin_counters[NUM_CHECKIN_COUNTERS];
sem_t security_checks[NUM_SECURITY_CHECKS];
sem_t baggage_claim_belts[NUM_BAGGAGE_CLAIM_BELTS];

// Function prototypes
void *passenger_thread(void *arg);
void *checkin_thread(void *arg);
void *security_thread(void *arg);
void *baggage_claim_thread(void *arg);

int main() {
  // Initialize semaphores
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    sem_init(&checkin_counters[i], 0, 1);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    sem_init(&security_checks[i], 0, 1);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    sem_init(&baggage_claim_belts[i], 0, 1);
  }

  // Create threads
  pthread_t passenger_threads[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_create(&passenger_threads[i], NULL, passenger_thread, (void *)i);
  }

  pthread_t checkin_threads[NUM_CHECKIN_COUNTERS];
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    pthread_create(&checkin_threads[i], NULL, checkin_thread, (void *)i);
  }

  pthread_t security_threads[NUM_SECURITY_CHECKS];
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    pthread_create(&security_threads[i], NULL, security_thread, (void *)i);
  }

  pthread_t baggage_claim_threads[NUM_BAGGAGE_CLAIM_BELTS];
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    pthread_create(&baggage_claim_threads[i], NULL, baggage_claim_thread, (void *)i);
  }

  // Join threads
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_join(passenger_threads[i], NULL);
  }
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    pthread_join(checkin_threads[i], NULL);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    pthread_join(security_threads[i], NULL);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    pthread_join(baggage_claim_threads[i], NULL);
  }

  // Destroy semaphores
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    sem_destroy(&checkin_counters[i]);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    sem_destroy(&security_checks[i]);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    sem_destroy(&baggage_claim_belts[i]);
  }

  return 0;
}

void *passenger_thread(void *arg) {
  int id = (int)arg;

  // Create baggage
  baggage_t baggage;
  baggage.id = id;
  baggage.checked_in = false;
  baggage.security_checked = false;
  baggage.claimed = false;

  // Check in baggage
  sem_wait(&checkin_counters[id % NUM_CHECKIN_COUNTERS]);
  baggage.checked_in = true;
  sem_post(&checkin_counters[id % NUM_CHECKIN_COUNTERS]);

  // Go through security
  sem_wait(&security_checks[id % NUM_SECURITY_CHECKS]);
  baggage.security_checked = true;
  sem_post(&security_checks[id % NUM_SECURITY_CHECKS]);

  // Claim baggage
  sem_wait(&baggage_claim_belts[id % NUM_BAGGAGE_CLAIM_BELTS]);
  baggage.claimed = true;
  sem_post(&baggage_claim_belts[id % NUM_BAGGAGE_CLAIM_BELTS]);

  return NULL;
}

void *checkin_thread(void *arg) {
  int id = (int)arg;

  while (true) {
    // Wait for a passenger to arrive
    sem_wait(&checkin_counters[id]);

    // Check in the passenger's baggage
    for (int i = 0; i < NUM_BAGS; i++) {
      if (!bags[i].checked_in) {
        bags[i].checked_in = true;
        break;
      }
    }

    // Signal that the passenger is checked in
    sem_post(&checkin_counters[id]);
  }

  return NULL;
}

void *security_thread(void *arg) {
  int id = (int)arg;

  while (true) {
    // Wait for a passenger to arrive
    sem_wait(&security_checks[id]);

    // Check the passenger's baggage
    for (int i = 0; i < NUM_BAGS; i++) {
      if (bags[i].checked_in && !bags[i].security_checked) {
        bags[i].security_checked = true;
        break;
      }
    }

    // Signal that the passenger is cleared through security
    sem_post(&security_checks[id]);
  }

  return NULL;
}

void *baggage_claim_thread(void *arg) {
  int id = (int)arg;

  while (true) {
    // Wait for a passenger to arrive
    sem_wait(&baggage_claim_belts[id]);

    // Claim the passenger's baggage
    for (int i = 0; i < NUM_BAGS; i++) {
      if (bags[i].security_checked && !bags[i].claimed) {
        bags[i].claimed = true;
        break;
      }
    }

    // Signal that the passenger has claimed their baggage
    sem_post(&baggage_claim_belts[id]);
  }

  return NULL;
}