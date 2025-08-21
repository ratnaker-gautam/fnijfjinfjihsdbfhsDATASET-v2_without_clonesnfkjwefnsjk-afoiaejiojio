//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

// Passenger and baggage types
#define PASSENGER 0
#define BAGGAGE 1

// Baggage statuses
#define WAITING 0
#define BOARDING 1
#define ARRIVED 2

// Simulation parameters
#define NUM_PASSENGERS 100
#define NUM_BAGS_PER_PASSENGER 1
#define NUM_CHECK_IN_COUNTERS 2
#define NUM_SECURITY_CHECKPOINTS 2
#define NUM_GATES 2
#define NUM_BAGGAGE_CLAIM_BELTS 2

// Semaphores
sem_t check_in_counters[NUM_CHECK_IN_COUNTERS];
sem_t security_checkpoints[NUM_SECURITY_CHECKPOINTS];
sem_t gates[NUM_GATES];
sem_t baggage_claim_belts[NUM_BAGGAGE_CLAIM_BELTS];

// Passenger and baggage structs
typedef struct {
    int type; // PASSENGER or BAGGAGE
    int id;
    int bags;
    int status; // WAITING, BOARDING, or ARRIVED
} person_t;

// Function to simulate a passenger checking in
void *check_in(void *arg) {
    person_t *person = (person_t *)arg;

    // Wait for a check-in counter to become available
    sem_wait(&check_in_counters[rand() % NUM_CHECK_IN_COUNTERS]);

    // Check in the passenger and their bags
    printf("Passenger %d checked in with %d bags.\n", person->id, person->bags);

    // Signal that the check-in counter is now available
    sem_post(&check_in_counters[rand() % NUM_CHECK_IN_COUNTERS]);

    // Go through security
    sem_wait(&security_checkpoints[rand() % NUM_SECURITY_CHECKPOINTS]);

    // Board the plane
    sem_wait(&gates[rand() % NUM_GATES]);

    // Arrive at the destination
    sem_wait(&baggage_claim_belts[rand() % NUM_BAGGAGE_CLAIM_BELTS]);

    printf("Passenger %d arrived and claimed their bags.\n", person->id);

    // Signal that the baggage claim belt is now available
    sem_post(&baggage_claim_belts[rand() % NUM_BAGGAGE_CLAIM_BELTS]);

    return NULL;
}

// Main function
int main() {
    // Initialize the semaphores
    for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
        sem_init(&check_in_counters[i], 0, 1);
    }
    for (int i = 0; i < NUM_SECURITY_CHECKPOINTS; i++) {
        sem_init(&security_checkpoints[i], 0, 1);
    }
    for (int i = 0; i < NUM_GATES; i++) {
        sem_init(&gates[i], 0, 1);
    }
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
        sem_init(&baggage_claim_belts[i], 0, 1);
    }

    // Create the passengers and their bags
    person_t passengers[NUM_PASSENGERS];
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].type = PASSENGER;
        passengers[i].id = i;
        passengers[i].bags = NUM_BAGS_PER_PASSENGER;
        passengers[i].status = WAITING;
    }

    // Create the baggage check-in threads
    pthread_t check_in_threads[NUM_PASSENGERS];
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        pthread_create(&check_in_threads[i], NULL, check_in, &passengers[i]);
    }

    // Join the baggage check-in threads
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        pthread_join(check_in_threads[i], NULL);
    }

    // Destroy the semaphores
    for (int i = 0; i < NUM_CHECK_IN_COUNTERS; i++) {
        sem_destroy(&check_in_counters[i]);
    }
    for (int i = 0; i < NUM_SECURITY_CHECKPOINTS; i++) {
        sem_destroy(&security_checkpoints[i]);
    }
    for (int i = 0; i < NUM_GATES; i++) {
        sem_destroy(&gates[i]);
    }
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
        sem_destroy(&baggage_claim_belts[i]);
    }

    return 0;
}