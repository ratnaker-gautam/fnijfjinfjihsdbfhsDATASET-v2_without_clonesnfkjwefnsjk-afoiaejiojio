//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

// Constants
#define NUM_BAGS 100
#define NUM_CHECKIN_COUNTERS 5
#define NUM_BAGGAGE_HANDLERS 10
#define NUM_BAGGAGE_CLAIMS 5
#define MAX_WAIT_TIME 10
#define MAX_TRANSFER_TIME 5

// Semaphores
sem_t checkin_counter_sems[NUM_CHECKIN_COUNTERS];
sem_t baggage_handler_sems[NUM_BAGGAGE_HANDLERS];
sem_t baggage_claim_sems[NUM_BAGGAGE_CLAIMS];

// Mutex
pthread_mutex_t baggage_list_mutex = PTHREAD_MUTEX_INITIALIZER;

// Baggage struct
typedef struct {
    int id;
    int checkin_counter;
    int baggage_handler;
    int baggage_claim;
    int status; // 0 = checked in, 1 = transferred to baggage handler, 2 = transferred to baggage claim, 3 = claimed
} baggage;

// Baggage list
baggage baggage_list[NUM_BAGS];

// Function to initialize the semaphores
void init_semaphores() {
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        sem_init(&checkin_counter_sems[i], 0, 1);
    }
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_init(&baggage_handler_sems[i], 0, 0);
    }
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        sem_init(&baggage_claim_sems[i], 0, 0);
    }
}

// Function to destroy the semaphores
void destroy_semaphores() {
    for (int i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        sem_destroy(&checkin_counter_sems[i]);
    }
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_destroy(&baggage_handler_sems[i]);
    }
    for (int i = 0; i < NUM_BAGGAGE_CLAIMS; i++) {
        sem_destroy(&baggage_claim_sems[i]);
    }
}

// Function to initialize the baggage list
void init_baggage_list() {
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage_list[i].id = i;
        baggage_list[i].checkin_counter = -1;
        baggage_list[i].baggage_handler = -1;
        baggage_list[i].baggage_claim = -1;
        baggage_list[i].status = 0;
    }
}

// Function to check in a bag
void *check_in_bag(void *arg) {
    int bag_id = *(int *)arg;

    // Wait for a checkin counter to become available
    sem_wait(&checkin_counter_sems[bag_id % NUM_CHECKIN_COUNTERS]);

    // Check in the bag
    baggage_list[bag_id].checkin_counter = bag_id % NUM_CHECKIN_COUNTERS;
    baggage_list[bag_id].status = 1;

    // Signal that the baggage handler can now transfer the bag
    sem_post(&baggage_handler_sems[bag_id % NUM_BAGGAGE_HANDLERS]);

    // Exit the thread
    pthread_exit(NULL);
}

// Function to transfer a bag to the baggage claim
void *transfer_bag_to_claim(void *arg) {
    int bag_id = *(int *)arg;

    // Wait for the bag to be transferred to the baggage handler
    sem_wait(&baggage_handler_sems[bag_id % NUM_BAGGAGE_HANDLERS]);

    // Transfer the bag to the baggage claim
    baggage_list[bag_id].baggage_handler = bag_id % NUM_BAGGAGE_HANDLERS;
    baggage_list[bag_id].baggage_claim = bag_id % NUM_BAGGAGE_CLAIMS;
    baggage_list[bag_id].status = 2;

    // Signal that the baggage claim can now claim the bag
    sem_post(&baggage_claim_sems[bag_id % NUM_BAGGAGE_CLAIMS]);

    // Exit the thread
    pthread_exit(NULL);
}

// Function to claim a bag
void *claim_bag(void *arg) {
    int bag_id = *(int *)arg;

    // Wait for the bag to be transferred to the baggage claim
    sem_wait(&baggage_claim_sems[bag_id % NUM_BAGGAGE_CLAIMS]);

    // Claim the bag
    baggage_list[bag_id].status = 3;

    // Exit the thread
    pthread_exit(NULL);
}

// Main function
int main() {
    // Initialize the semaphores
    init_semaphores();

    // Initialize the baggage list
    init_baggage_list();

    // Create the threads
    pthread_t checkin_threads[NUM_BAGS];
    pthread_t transfer_threads[NUM_BAGS];
    pthread_t claim_threads[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_create(&checkin_threads[i], NULL, check_in_bag, &i);
        pthread_create(&transfer_threads[i], NULL, transfer_bag_to_claim, &i);
        pthread_create(&claim_threads[i], NULL, claim_bag, &i);
    }

    // Join the threads
    for (int i = 0; i < NUM_BAGS; i++) {
        pthread_join(checkin_threads[i], NULL);
        pthread_join(transfer_threads[i], NULL);
        pthread_join(claim_threads[i], NULL);
    }

    // Destroy the semaphores
    destroy_semaphores();

    return 0;
}