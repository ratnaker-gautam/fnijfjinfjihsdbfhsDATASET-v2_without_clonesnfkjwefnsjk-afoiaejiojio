//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 5
#define NUM_BAGGAGE_HANDLERS 10

// Baggage
typedef struct baggage {
    int id;
    int weight;
    int destination;
} baggage_t;

// Check-in counter
typedef struct checkin_counter {
    int id;
    int num_bags;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} checkin_counter_t;

// Baggage handler
typedef struct baggage_handler {
    int id;
    int num_bags_handled;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
} baggage_handler_t;

// Global variables
baggage_t bags[NUM_BAGS];
checkin_counter_t checkin_counters[NUM_CHECKIN_COUNTERS];
baggage_handler_t baggage_handlers[NUM_BAGGAGE_HANDLERS];

// Function to generate a random baggage
void generate_baggage(baggage_t *bag) {
    bag->id = rand() % NUM_BAGS;
    bag->weight = rand() % 50;
    bag->destination = rand() % 10;
}

// Function to simulate a check-in counter
void *checkin_counter_func(void *arg) {
    checkin_counter_t *counter = (checkin_counter_t *)arg;

    while (1) {
        // Wait for a bag to be checked in
        pthread_mutex_lock(&counter->mutex);
        while (counter->num_bags == 0) {
            pthread_cond_wait(&counter->cond, &counter->mutex);
        }

        // Check in a bag
        baggage_t bag = bags[counter->num_bags - 1];
        counter->num_bags--;

        // Signal to the baggage handlers that a bag is ready
        pthread_cond_broadcast(&baggage_handlers[bag.destination].cond);

        // Unlock the mutex
        pthread_mutex_unlock(&counter->mutex);
    }

    return NULL;
}

// Function to simulate a baggage handler
void *baggage_handler_func(void *arg) {
    baggage_handler_t *handler = (baggage_handler_t *)arg;

    while (1) {
        // Wait for a bag to be ready
        pthread_mutex_lock(&handler->mutex);
        while (handler->num_bags_handled == 0) {
            pthread_cond_wait(&handler->cond, &handler->mutex);
        }

        // Handle a bag
        handler->num_bags_handled--;

        // Signal to the check-in counters that a bag has been handled
        pthread_cond_broadcast(&checkin_counters[handler->id].cond);

        // Unlock the mutex
        pthread_mutex_unlock(&handler->mutex);
    }

    return NULL;
}

int main() {
    // Initialize the random seed
    srand(time(NULL));

    // Generate the baggage
    for (int i = 0; i < NUM_BAGS; i++) {
        generate_baggage(&bags[i]);
    }

    // Initialize the check-in counters
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        checkin_counters[i].id = i;
        checkin_counters[i].num_bags = 0;
        pthread_mutex_init(&checkin_counters[i].mutex, NULL);
        pthread_cond_init(&checkin_counters[i].cond, NULL);
    }

    // Initialize the baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        baggage_handlers[i].id = i;
        baggage_handlers[i].num_bags_handled = 0;
        pthread_mutex_init(&baggage_handlers[i].mutex, NULL);
        pthread_cond_init(&baggage_handlers[i].cond, NULL);
    }

    // Create the threads
    pthread_t checkin_counter_threads[NUM_CHECKIN_COUNTERS];
    pthread_t baggage_handler_threads[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        pthread_create(&checkin_counter_threads[i], NULL, checkin_counter_func, &checkin_counters[i]);
    }
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&baggage_handler_threads[i], NULL, baggage_handler_func, &baggage_handlers[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        pthread_join(checkin_counter_threads[i], NULL);
    }
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(baggage_handler_threads[i], NULL);
    }

    return 0;
}