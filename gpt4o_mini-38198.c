//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10
#define MAX_BAG_WEIGHT 20
#define MIN_BAG_WEIGHT 5

sem_t bags_available;
sem_t slots_available;

typedef struct Bag {
    int id;
    int weight;
} Bag;

Bag baggage[NUM_BAGS];
int count = 0;

void* baggage_handler(void* arg) {
    while (1) {
        sem_wait(&bags_available);
        // Critical section
        if (count > 0) {
            Bag bag = baggage[--count];
            printf("Handler %ld processing bag id: %d with weight: %d\n", (long)arg, bag.id, bag.weight);
            sleep(1); // Simulating processing time
        }
        sem_post(&slots_available);
        usleep(rand() % 500000); // Simulating time before next request
    }
}

void* baggage_creator(void* arg) {
    for (int i = 0; i < NUM_BAGS; i++) {
        Bag bag;
        bag.id = i + 1;
        bag.weight = (rand() % (MAX_BAG_WEIGHT - MIN_BAG_WEIGHT + 1)) + MIN_BAG_WEIGHT;
        
        sem_wait(&slots_available);
        // Critical section
        baggage[count++] = bag;
        printf("Created bag id: %d with weight: %d\n", bag.id, bag.weight);
        sem_post(&bags_available);
        usleep(rand() % 1000000); // Simulating bag creation time
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS], creator;
    sem_init(&bags_available, 0, 0);
    sem_init(&slots_available, 0, NUM_BAGS);

    // Create baggage handlers
    for (long i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)i);
    }

    // Create baggage creator
    pthread_create(&creator, NULL, baggage_creator, NULL);

    // Wait for the creator to finish
    pthread_join(creator, NULL);

    // Signal all handlers to quit
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_post(&bags_available);
    }

    // Join all handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    sem_destroy(&bags_available);
    sem_destroy(&slots_available);

    printf("Baggage handling simulation ended.\n");
    return 0;
}