//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGS 100
#define NUM_CHECK_IN_COUNTERS 4
#define NUM_SECURITY_CHECKS 2
#define NUM_BAGGAGE_CLAIM_BELTS 3

// Semaphores to control access to shared resources
sem_t check_in_counters;
sem_t security_checks;
sem_t baggage_claim_belts;

// Mutex to protect the shared variable 'bags_checked_in'
pthread_mutex_t bags_checked_in_lock;

// Shared variable to keep track of the number of bags that have been checked in
int bags_checked_in = 0;

// Function to simulate a passenger checking in their bag
void *check_in_bag(void *arg) {
  // Get the passenger's bag number
  int bag_num = *(int *)arg;

  // Wait for a check-in counter to become available
  sem_wait(&check_in_counters);

  // Check in the bag
  printf("Passenger %d checked in bag %d\n", getpid(), bag_num);

  // Increment the number of bags that have been checked in
  pthread_mutex_lock(&bags_checked_in_lock);
  bags_checked_in++;
  pthread_mutex_unlock(&bags_checked_in_lock);

  // Signal that the check-in counter is now available
  sem_post(&check_in_counters);

  return NULL;
}

// Function to simulate a security check
void *security_check_bag(void *arg) {
  // Get the bag's number
  int bag_num = *(int *)arg;

  // Wait for a security check to become available
  sem_wait(&security_checks);

  // Perform the security check
  printf("Bag %d passed security check\n", bag_num);

  // Signal that the security check is now available
  sem_post(&security_checks);

  return NULL;
}

// Function to simulate a baggage claim belt
void *baggage_claim_belt(void *arg) {
  // Get the baggage claim belt number
  int belt_num = *(int *)arg;

  // Wait for a bag to arrive on the belt
  sem_wait(&baggage_claim_belts);

  // Claim the bag
  printf("Bag %d claimed on belt %d\n", getpid(), belt_num);

  // Signal that the baggage claim belt is now available
  sem_post(&baggage_claim_belts);

  return NULL;
}

int main() {
  // Initialize the semaphores
  sem_init(&check_in_counters, 0, NUM_CHECK_IN_COUNTERS);
  sem_init(&security_checks, 0, NUM_SECURITY_CHECKS);
  sem_init(&baggage_claim_belts, 0, NUM_BAGGAGE_CLAIM_BELTS);

  // Initialize the mutex
  pthread_mutex_init(&bags_checked_in_lock, NULL);

  // Create the threads
  pthread_t check_in_threads[NUM_BAGS];
  pthread_t security_check_threads[NUM_BAGS];
  pthread_t baggage_claim_threads[NUM_BAGS];

  // Create the bags
  int bags[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    bags[i] = i;
  }

  // Start the threads
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_create(&check_in_threads[i], NULL, check_in_bag, &bags[i]);
    pthread_create(&security_check_threads[i], NULL, security_check_bag, &bags[i]);
    pthread_create(&baggage_claim_threads[i], NULL, baggage_claim_belt, &bags[i]);
  }

  // Join the threads
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_join(check_in_threads[i], NULL);
    pthread_join(security_check_threads[i], NULL);
    pthread_join(baggage_claim_threads[i], NULL);
  }

  // Destroy the semaphores and mutex
  sem_destroy(&check_in_counters);
  sem_destroy(&security_checks);
  sem_destroy(&baggage_claim_belts);
  pthread_mutex_destroy(&bags_checked_in_lock);

  return 0;
}