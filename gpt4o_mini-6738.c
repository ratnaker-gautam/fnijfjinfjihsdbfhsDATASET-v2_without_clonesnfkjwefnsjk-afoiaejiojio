//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE 10
#define NUM_CHECK_IN_STATIONS 2
#define NUM_BELTS 3

sem_t check_in_semaphore;
sem_t belt_semaphore[NUM_BELTS];
int luggage_count = 0;

void* check_in(void* id) {
    int baggage_id = *(int*)id;
    printf("Baggage %d arriving for check-in.\n", baggage_id);
    sem_wait(&check_in_semaphore); // Wait for check-in station to be available

    printf("Baggage %d is being checked in...\n", baggage_id);
    sleep(rand() % 3 + 1); // Simulating time taken for check-in
    printf("Baggage %d has been checked in.\n", baggage_id);
    
    sem_post(&check_in_semaphore); // Release check-in station

    // Send baggage to the conveyor belt
    int belt_id = baggage_id % NUM_BELTS;
    sem_wait(&belt_semaphore[belt_id]); // Wait for conveyor belt

    printf("Baggage %d is now on conveyor belt %d.\n", baggage_id, belt_id);
    sleep(rand() % 3 + 1); // Simulating time taken on conveyor belt
    printf("Baggage %d has left conveyor belt %d.\n", baggage_id, belt_id);

    sem_post(&belt_semaphore[belt_id]); // Release conveyor belt
    return NULL;
}

void* baggage_handler(void* id) {
    int baggage_id = *(int*)id;
    printf("Baggage handler is preparing for baggage %d...\n", baggage_id);
    sleep(rand() % 3 + 1); // Simulating time for handler preparation
    printf("Baggage handler has processed baggage %d.\n", baggage_id);
    return NULL;
}

int main() {
    pthread_t luggage_threads[NUM_BAGGAGE], handler_threads[NUM_BAGGAGE];
    int baggage_ids[NUM_BAGGAGE];

    // Initialize semaphores
    sem_init(&check_in_semaphore, 0, NUM_CHECK_IN_STATIONS);
    for (int i = 0; i < NUM_BELTS; i++) {
        sem_init(&belt_semaphore[i], 0, 1); // Invasive semaphore for belt
    }

    for (int i = 0; i < NUM_BAGGAGE; i++) {
        baggage_ids[i] = i + 1;
        pthread_create(&luggage_threads[i], NULL, check_in, &baggage_ids[i]);
    }

    // Wait for all check-in threads to finish
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_join(luggage_threads[i], NULL);
        pthread_create(&handler_threads[i], NULL, baggage_handler, &baggage_ids[i]);
    }

    // Wait for all baggage handler threads to finish
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        pthread_join(handler_threads[i], NULL);
    }

    // Clean up
    sem_destroy(&check_in_semaphore);
    for (int i = 0; i < NUM_BELTS; i++) {
        sem_destroy(&belt_semaphore[i]);
    }

    printf("All baggage has been checked in and processed.\n");
    return 0;
}