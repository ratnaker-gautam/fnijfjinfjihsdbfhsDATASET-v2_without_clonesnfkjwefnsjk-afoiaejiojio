//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggageQueue[NUM_BAGGAGE];
int baggageCount = 0;

sem_t mutex;
sem_t empty;
sem_t full;

void* conveyor_belt(void* arg) {
    int conveyorId = *((int*)arg);
    while (1) {
        sem_wait(&full);
        sem_wait(&mutex);

        // Picking up a baggage from the queue
        if (baggageCount > 0) {
            Baggage bag = baggageQueue[--baggageCount];
            printf("Conveyor %d processing baggage %d with weight %d kg\n", conveyorId, bag.id, bag.weight);
            // Simulate processing time
            sleep(1);
        }

        sem_post(&mutex);
        sem_post(&empty);
        sleep(rand() % 2);  // Simulate random processing time before picking next baggage
    }
    return NULL;
}

void* baggage_handler(void* arg) {
    while (1) {
        // Create a new baggage item
        sem_wait(&empty);
        sem_wait(&mutex);

        if (baggageCount < NUM_BAGGAGE) {
            Baggage newBag;
            newBag.id = baggageCount + 1;  // Baggage id starts from 1
            newBag.weight = rand() % 20 + 1;  // Generate weight between 1 and 20 kg
            baggageQueue[baggageCount++] = newBag;

            printf("Baggage handler added baggage %d with weight %d kg\n", newBag.id, newBag.weight);
        }

        sem_post(&mutex);
        sem_post(&full);
        sleep(rand() % 3);  // Simulate random time to add new baggage
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_CONVEYORS];
    pthread_t baggageThread;
    int conveyorIds[NUM_CONVEYORS];

    // Initialize semaphores
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, NUM_BAGGAGE);
    sem_init(&full, 0, 0);

    // Create baggage handler thread
    pthread_create(&baggageThread, NULL, baggage_handler, NULL);

    // Create conveyor belt threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorIds[i] = i + 1;  // Conveyor IDs start from 1
        pthread_create(&handlers[i], NULL, conveyor_belt, (void*)&conveyorIds[i]);
    }

    // Wait for the baggage handler thread to finish
    pthread_join(baggageThread, NULL);

    // Cleanup: Optionally we could join conveyor threads, but they run indefinitely
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_cancel(handlers[i]);
    }

    // Destroy semaphores
    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);
    
    return 0;
}