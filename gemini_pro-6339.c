//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

// Constants
#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 4
#define NUM_BAGGAGE_HANDLERS 6
#define NUM_BAGGAGE_CLAIM_AREAS 2

// Semaphores
sem_t checkin_counters;
sem_t baggage_handlers;
sem_t baggage_claim_areas;

// Mutex
pthread_mutex_t baggage_system;

// Baggage struct
typedef struct {
    int id;
    int checkin_counter;
    int baggage_handler;
    int baggage_claim_area;
    int status; // 0 = Waiting to be checked in, 1 = Checked in, 2 = Waiting to be handled, 3 = Handled, 4 = Waiting to be claimed, 5 = Claimed
} baggage;

// Baggage list
baggage bags[NUM_BAGS];

// Passenger thread function
void *passenger(void *arg) {
    int id = *(int *)arg;

    // Create baggage with this passenger's ID and random checkin counter
    bags[id].id = id;
    bags[id].checkin_counter = rand() % NUM_CHECKIN_COUNTERS;

    // Wait for a checkin counter to become available and check in the baggage
    sem_wait(&checkin_counters);
    pthread_mutex_lock(&baggage_system);
    bags[id].status = 1;
    printf("Passenger %d checked in baggage %d at counter %d\n", id, id, bags[id].checkin_counter);
    pthread_mutex_unlock(&baggage_system);
    sem_post(&checkin_counters);

    // Wait for a baggage handler to become available and hand over the baggage
    sem_wait(&baggage_handlers);
    pthread_mutex_lock(&baggage_system);
    bags[id].status = 2;
    bags[id].baggage_handler = rand() % NUM_BAGGAGE_HANDLERS;
    printf("Passenger %d handed baggage %d to handler %d\n", id, id, bags[id].baggage_handler);
    pthread_mutex_unlock(&baggage_system);
    sem_post(&baggage_handlers);

    // Wait for the baggage to be claimed and claim it
    sem_wait(&baggage_claim_areas);
    pthread_mutex_lock(&baggage_system);
    bags[id].status = 5;
    bags[id].baggage_claim_area = rand() % NUM_BAGGAGE_CLAIM_AREAS;
    printf("Passenger %d claimed baggage %d at area %d\n", id, id, bags[id].baggage_claim_area);
    pthread_mutex_unlock(&baggage_system);
    sem_post(&baggage_claim_areas);

    return NULL;
}

// Baggage handler thread function
void *baggage_handler(void *arg) {
    int id = *(int *)arg;

    while (1) {
        // Wait for a baggage to become available and handle it
        sem_wait(&baggage_handlers);
        pthread_mutex_lock(&baggage_system);
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 2 && bags[i].baggage_handler == id) {
                bags[i].status = 3;
                printf("Handler %d handled baggage %d\n", id, bags[i].id);
                break;
            }
        }
        pthread_mutex_unlock(&baggage_system);
        sem_post(&baggage_handlers);
    }

    return NULL;
}

int main() {
    // Initialize semaphores
    sem_init(&checkin_counters, 0, NUM_CHECKIN_COUNTERS);
    sem_init(&baggage_handlers, 0, NUM_BAGGAGE_HANDLERS);
    sem_init(&baggage_claim_areas, 0, NUM_BAGGAGE_CLAIM_AREAS);

    // Initialize mutex
    pthread_mutex_init(&baggage_system, NULL);

    // Initialize baggage
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = -1;
        bags[i].checkin_counter = -1;
        bags[i].baggage_handler = -1;
        bags[i].baggage_claim_area = -1;
        bags[i].status = 0;
    }

    // Create passenger threads
    pthread_t passengers[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        int *arg = malloc(sizeof(int));
        *arg = i;
        pthread_create(&passengers[i], NULL, passenger, arg);
    }

    // Create baggage handler threads
    pthread_t baggage_handlers[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        int *arg = malloc(sizeof(int));
        *arg = i;
        pthread_create(&baggage_handlers[i], NULL, baggage_handler, arg);
    }

    // Join passenger threads
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_join(passengers[i], NULL);
    }

    // Join baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(baggage_handlers[i], NULL);
    }

    // Destroy semaphores and mutex
    sem_destroy(&checkin_counters);
    sem_destroy(&baggage_handlers);
    sem_destroy(&baggage_claim_areas);
    pthread_mutex_destroy(&baggage_system);

    return 0;
}