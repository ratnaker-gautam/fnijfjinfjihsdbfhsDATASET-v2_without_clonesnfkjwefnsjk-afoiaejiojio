//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Baggage handling system parameters
#define NUM_BAGS 1000
#define NUM_CHECK_IN_COUNTERS 4
#define NUM_SECURITY_CHECKS 2
#define NUM_BAGGAGE_CLAIM_BELTS 3

// Semaphores for synchronization
sem_t check_in_counters;
sem_t security_checks;
sem_t baggage_claim_belts;

// Mutex for shared data
pthread_mutex_t baggage_mutex;

// Baggage queue
struct baggage {
    int id;
    int weight;
    int destination;
};

struct baggage baggage_queue[NUM_BAGS];
int baggage_queue_head = 0;
int baggage_queue_tail = 0;

// Passenger threads
void *passenger(void *arg) {
    int id = (int) arg;

    // Create a new bag
    struct baggage bag;
    bag.id = id;
    bag.weight = rand() % 50 + 1;
    bag.destination = rand() % NUM_BAGGAGE_CLAIM_BELTS;

    // Check in the bag
    sem_wait(&check_in_counters);
    pthread_mutex_lock(&baggage_mutex);
    baggage_queue[baggage_queue_tail] = bag;
    baggage_queue_tail = (baggage_queue_tail + 1) % NUM_BAGS;
    pthread_mutex_unlock(&baggage_mutex);
    sem_post(&check_in_counters);

    // Go through security
    sem_wait(&security_checks);
    // ...
    sem_post(&security_checks);

    // Claim the bag
    sem_wait(&baggage_claim_belts);
    // ...
    sem_post(&baggage_claim_belts);

    return NULL;
}

// Baggage handler threads
void *baggage_handler(void *arg) {
    int id = (int) arg;

    while (1) {
        // Get a bag from the queue
        sem_wait(&check_in_counters);
        pthread_mutex_lock(&baggage_mutex);
        struct baggage bag = baggage_queue[baggage_queue_head];
        baggage_queue_head = (baggage_queue_head + 1) % NUM_BAGS;
        pthread_mutex_unlock(&baggage_mutex);
        sem_post(&check_in_counters);

        // Process the bag
        // ...

        // Put the bag on the baggage claim belt
        sem_wait(&baggage_claim_belts);
        // ...
        sem_post(&baggage_claim_belts);
    }

    return NULL;
}

int main() {
    // Initialize semaphores and mutex
    sem_init(&check_in_counters, 0, NUM_CHECK_IN_COUNTERS);
    sem_init(&security_checks, 0, NUM_SECURITY_CHECKS);
    sem_init(&baggage_claim_belts, 0, NUM_BAGGAGE_CLAIM_BELTS);
    pthread_mutex_init(&baggage_mutex, NULL);

    // Create passenger threads
    pthread_t passenger_threads[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_create(&passenger_threads[i], NULL, passenger, (void *) i);
    }

    // Create baggage handler threads
    pthread_t baggage_handler_threads[NUM_BAGGAGE_CLAIM_BELTS];
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
        pthread_create(&baggage_handler_threads[i], NULL, baggage_handler, (void *) i);
    }

    // Join passenger threads
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_join(passenger_threads[i], NULL);
    }

    // Join baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_CLAIM_BELTS; i++) {
        pthread_join(baggage_handler_threads[i], NULL);
    }

    // Destroy semaphores and mutex
    sem_destroy(&check_in_counters);
    sem_destroy(&security_checks);
    sem_destroy(&baggage_claim_belts);
    pthread_mutex_destroy(&baggage_mutex);

    return 0;
}