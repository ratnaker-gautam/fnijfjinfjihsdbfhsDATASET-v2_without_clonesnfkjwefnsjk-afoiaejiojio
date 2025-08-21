//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: future-proof
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

// Baggage handling system states
enum state {ARRIVING, WAITING, LOADING, DEPARTING};

// Baggage handling system parameters
#define NUM_BAGS 100
#define NUM_CHECKERS 2
#define NUM_LOADERS 2
#define CHECK_TIME 2
#define LOAD_TIME 4
#define ARRIVAL_RATE 5
#define DEPARTURE_RATE 5

// Shared variables
int bags_waiting = 0;
enum state system_state = ARRIVING;
sem_t checker_sem, loader_sem, arrival_sem, departure_sem;

// Thread functions
void *checker(void *arg) {
  while (true) {
    sem_wait(&checker_sem);
    if (system_state == ARRIVING) {
      printf("Checker is checking a bag.\n");
      sleep(CHECK_TIME);
      sem_post(&loader_sem);
      bags_waiting++;
    }
  }
  return NULL;
}

void *loader(void *arg) {
  while (true) {
    sem_wait(&loader_sem);
    if (system_state == LOADING) {
      printf("Loader is loading a bag.\n");
      sleep(LOAD_TIME);
      sem_post(&departure_sem);
      bags_waiting--;
    }
  }
  return NULL;
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Initialize semaphores
  sem_init(&checker_sem, 0, NUM_CHECKERS);
  sem_init(&loader_sem, 0, 0);
  sem_init(&arrival_sem, 0, ARRIVAL_RATE);
  sem_init(&departure_sem, 0, 0);

  // Create threads
  pthread_t checker_threads[NUM_CHECKERS];
  for (int i = 0; i < NUM_CHECKERS; i++) {
    pthread_create(&checker_threads[i], NULL, checker, NULL);
  }

  pthread_t loader_threads[NUM_LOADERS];
  for (int i = 0; i < NUM_LOADERS; i++) {
    pthread_create(&loader_threads[i], NULL, loader, NULL);
  }

  // Main simulation loop
  while (true) {
    // Check for arrivals
    sem_wait(&arrival_sem);
    if (bags_waiting < NUM_BAGS) {
      system_state = ARRIVING;
      sem_post(&checker_sem);
    }

    // Check for departures
    sem_wait(&departure_sem);
    if (bags_waiting > 0) {
      system_state = LOADING;
      sem_post(&loader_sem);
    } else {
      system_state = DEPARTING;
    }
  }

  // Join threads
  for (int i = 0; i < NUM_CHECKERS; i++) {
    pthread_join(checker_threads[i], NULL);
  }

  for (int i = 0; i < NUM_LOADERS; i++) {
    pthread_join(loader_threads[i], NULL);
  }

  // Destroy semaphores
  sem_destroy(&checker_sem);
  sem_destroy(&loader_sem);
  sem_destroy(&arrival_sem);
  sem_destroy(&departure_sem);

  return 0;
}