//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Baggage handling system parameters
#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 5
#define NUM_SECURITY_CHECKS 3
#define NUM_BAGGAGE_CLAIM_BELTS 4

// Baggage status
#define CHECKED_IN 0
#define SECURITY_CHECK 1
#define BAGGAGE_CLAIM 2

// Semaphores
sem_t checkin_counter_sems[NUM_CHECKIN_COUNTERS];
sem_t security_check_sems[NUM_SECURITY_CHECKS];
sem_t baggage_claim_sems[NUM_BAGGAGE_CLAIM_BELTS];

// Mutex to protect shared data
pthread_mutex_t baggage_status_mutex = PTHREAD_MUTEX_INITIALIZER;

// Baggage status array
int baggage_status[NUM_BAGS];

// Function to simulate check-in
void *checkin_baggage(void *arg) {
  int bag_id = *(int *)arg;

  // Wait for a check-in counter to become available
  sem_wait(&checkin_counter_sems[rand() % NUM_CHECKIN_COUNTERS]);

  // Check in the baggage
  pthread_mutex_lock(&baggage_status_mutex);
  baggage_status[bag_id] = CHECKED_IN;
  pthread_mutex_unlock(&baggage_status_mutex);

  // Signal that the check-in counter is available
  sem_post(&checkin_counter_sems[rand() % NUM_CHECKIN_COUNTERS]);

  printf("Bag %d checked in\n", bag_id);

  return NULL;
}

// Function to simulate security check
void *security_check_baggage(void *arg) {
  int bag_id = *(int *)arg;

  // Wait for a security check to become available
  sem_wait(&security_check_sems[rand() % NUM_SECURITY_CHECKS]);

  // Perform the security check
  sleep(rand() % 5);  // Simulate the time taken for security check

  // Update the baggage status
  pthread_mutex_lock(&baggage_status_mutex);
  baggage_status[bag_id] = SECURITY_CHECK;
  pthread_mutex_unlock(&baggage_status_mutex);

  // Signal that the security check is available
  sem_post(&security_check_sems[rand() % NUM_SECURITY_CHECKS]);

  printf("Bag %d passed security check\n", bag_id);

  return NULL;
}

// Function to simulate baggage claim
void *claim_baggage(void *arg) {
  int bag_id = *(int *)arg;

  // Wait for the baggage claim belt to become available
  sem_wait(&baggage_claim_sems[rand() % NUM_BAGGAGE_CLAIM_BELTS]);

  // Claim the baggage
  pthread_mutex_lock(&baggage_status_mutex);
  baggage_status[bag_id] = BAGGAGE_CLAIM;
  pthread_mutex_unlock(&baggage_status_mutex);

  // Signal that the baggage claim belt is available
  sem_post(&baggage_claim_sems[rand() % NUM_BAGGAGE_CLAIM_BELTS]);

  printf("Bag %d claimed\n", bag_id);

  return NULL;
}

int main() {
  // Initialize semaphores
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    sem_init(&checkin_counter_sems[i], 0, 1);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    sem_init(&security_check_sems[i], 0, 1);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    sem_init(&baggage_claim_sems[i], 0, 1);
  }

  // Initialize baggage status array
  for (int i = 0; i < NUM_BAGS; i++) {
    baggage_status[i] = CHECKED_IN;
  }

  // Create threads to simulate baggage handling
  pthread_t checkin_threads[NUM_BAGS];
  pthread_t security_check_threads[NUM_BAGS];
  pthread_t claim_threads[NUM_BAGS];
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_create(&checkin_threads[i], NULL, checkin_baggage, &i);
    pthread_create(&security_check_threads[i], NULL, security_check_baggage, &i);
    pthread_create(&claim_threads[i], NULL, claim_baggage, &i);
  }

  // Join the threads
  for (int i = 0; i < NUM_BAGS; i++) {
    pthread_join(checkin_threads[i], NULL);
    pthread_join(security_check_threads[i], NULL);
    pthread_join(claim_threads[i], NULL);
  }

  // Destroy semaphores
  for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
    sem_destroy(&checkin_counter_sems[i]);
  }
  for (int i = 0; i < NUM_SECURITY_CHECKS; i++) {
    sem_destroy(&security_check_sems[i]);
  }
  for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
    sem_destroy(&baggage_claim_sems[i]);
  }

  return 0;
}