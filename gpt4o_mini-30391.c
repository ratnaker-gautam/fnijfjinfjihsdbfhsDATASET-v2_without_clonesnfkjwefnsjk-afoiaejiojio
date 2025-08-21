//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

sem_t empty;
sem_t full;

int baggage_count = 0;

typedef struct {
    int bag_id;
    int conveyor_id;
} Baggage;

Baggage baggage_queue[MAX_BAGS];
int in = 0;
int out = 0;

void* producer(void* arg) {
    int bag_id = 0;
    while (1) {
        sem_wait(&empty); // Wait for an empty space
        // Simulate baggage creation
        Baggage new_bag;
        new_bag.bag_id = bag_id++;
        new_bag.conveyor_id = rand() % NUM_CONVEYORS; // Choose a conveyor randomly

        baggage_queue[in] = new_bag;
        in = (in + 1) % MAX_BAGS;
        
        printf("Produced: Bag ID = %d, Conveyor ID = %d\n", new_bag.bag_id, new_bag.conveyor_id);
        baggage_count++;
        
        sem_post(&full); // Signal that a bag has been added

        sleep(rand() % 3); // Sleep for a random time before producing the next bag
    }
    return NULL;
}

void* consumer(void* arg) {
    while (1) {
        sem_wait(&full); // Wait for a bag to be available
        Baggage bag = baggage_queue[out];
        out = (out + 1) % MAX_BAGS;

        printf("Consumed: Bag ID = %d from Conveyor ID = %d\n", bag.bag_id, bag.conveyor_id);
        baggage_count--;

        sem_post(&empty); // Signal that a bag has been removed
        sleep(rand() % 2); // Simulate time taken to handle the bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    sem_init(&empty, 0, MAX_BAGS); // Initialize semaphore for empty slots
    sem_init(&full, 0, 0); // Initialize semaphore for full slots

    pthread_t producer_thread;
    pthread_t consumer_threads[NUM_CONVEYORS];

    pthread_create(&producer_thread, NULL, producer, NULL);
    
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&consumer_threads[i], NULL, consumer, NULL);
    }

    pthread_join(producer_thread, NULL);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(consumer_threads[i], NULL);
    }

    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}