//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGS 100
#define NUM_CHECKIN 5
#define NUM_SECURITY 3
#define NUM_BAGGAGE_CLAIM 2

// Semaphores
sem_t checkin_queue;
sem_t security_queue;
sem_t baggage_claim_queue;

// Mutex
pthread_mutex_t baggage_claim_mutex;

// Baggage struct
typedef struct baggage {
  int id;
  int checkin_time;
  int security_time;
  int baggage_claim_time;
} baggage_t;

// Baggage queue
baggage_t baggage_queue[NUM_BAGS];

// Checkin thread
void *checkin(void *arg) {
  int id = *(int *)arg;

  while (1) {
    // Generate a new baggage
    baggage_t baggage;
    baggage.id = id;
    baggage.checkin_time = time(NULL);

    // Add the baggage to the queue
    sem_wait(&checkin_queue);
    baggage_queue[id] = baggage;
    sem_post(&checkin_queue);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

// Security thread
void *security(void *arg) {
  int id = *(int *)arg;

  while (1) {
    // Get the next baggage from the queue
    baggage_t baggage;
    sem_wait(&security_queue);
    baggage = baggage_queue[id];
    sem_post(&security_queue);

    // Process the baggage
    baggage.security_time = time(NULL);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

// Baggage claim thread
void *baggage_claim(void *arg) {
  int id = *(int *)arg;

  while (1) {
    // Get the next baggage from the queue
    baggage_t baggage;
    sem_wait(&baggage_claim_queue);
    baggage = baggage_queue[id];
    sem_post(&baggage_claim_queue);

    // Claim the baggage
    pthread_mutex_lock(&baggage_claim_mutex);
    baggage.baggage_claim_time = time(NULL);
    pthread_mutex_unlock(&baggage_claim_mutex);

    // Sleep for a random amount of time
    sleep(rand() % 5);
  }

  return NULL;
}

int main() {
  // Initialize the semaphores
  sem_init(&checkin_queue, 0, NUM_CHECKIN);
  sem_init(&security_queue, 0, NUM_SECURITY);
  sem_init(&baggage_claim_queue, 0, NUM_BAGGAGE_CLAIM);

  // Initialize the mutex
  pthread_mutex_init(&baggage_claim_mutex, NULL);

  // Create the threads
  pthread_t checkin_threads[NUM_CHECKIN];
  pthread_t security_threads[NUM_SECURITY];
  pthread_t baggage_claim_threads[NUM_BAGGAGE_CLAIM];

  for (int i = 0; i < NUM_CHECKIN; i++) {
    pthread_create(&checkin_threads[i], NULL, checkin, (void *)&i);
  }

  for (int i = 0; i < NUM_SECURITY; i++) {
    pthread_create(&security_threads[i], NULL, security, (void *)&i);
  }

  for (int i = 0; i < NUM_BAGGAGE_CLAIM; i++) {
    pthread_create(&baggage_claim_threads[i], NULL, baggage_claim, (void *)&i);
  }

  // Join the threads
  for (int i = 0; i < NUM_CHECKIN; i++) {
    pthread_join(checkin_threads[i], NULL);
  }

  for (int i = 0; i < NUM_SECURITY; i++) {
    pthread_join(security_threads[i], NULL);
  }

  for (int i = 0; i < NUM_BAGGAGE_CLAIM; i++) {
    pthread_join(baggage_claim_threads[i], NULL);
  }

  // Destroy the semaphores and mutex
  sem_destroy(&checkin_queue);
  sem_destroy(&security_queue);
  sem_destroy(&baggage_claim_queue);

  pthread_mutex_destroy(&baggage_claim_mutex);

  return 0;
}