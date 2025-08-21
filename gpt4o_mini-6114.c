//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 50
#define MAX_CONVEYORS 3
#define MAX_LOAD_PER_CONVEYOR 5

typedef struct {
    int id;
    char owner[20];
} Baggage;

Baggage baggageQueue[MAX_BAGS];
int bagCount = 0;

sem_t baggageSemaphore;
pthread_mutex_t baggageMutex;

void *conveyorBelt(void *arg) {
    int conveyorId = *((int *)arg);
    while (1) {
        sem_wait(&baggageSemaphore);
        pthread_mutex_lock(&baggageMutex);

        if (bagCount > 0) {
            Baggage bag = baggageQueue[0];
            for (int i = 0; i < bagCount - 1; i++) {
                baggageQueue[i] = baggageQueue[i + 1];
            }
            bagCount--;

            printf("Conveyor %d is processing bag %d for %s.\n", conveyorId, bag.id, bag.owner);
            sleep(rand() % 3 + 1);  // Simulate time taken to process the baggage

        } else {
            printf("Conveyor %d found no bags to process.\n", conveyorId);
        }

        pthread_mutex_unlock(&baggageMutex);
        sleep(1);  // Wait before checking for another bag
    }
    return NULL;
}

void *baggageGenerator(void *arg) {
    while (1) {
        pthread_mutex_lock(&baggageMutex);

        if (bagCount < MAX_BAGS) {
            Baggage newBag;
            newBag.id = bagCount + 1;
            snprintf(newBag.owner, sizeof(newBag.owner), "Passenger%d", newBag.id);
            baggageQueue[bagCount++] = newBag;

            printf("Generated new bag %d for %s. Total bags: %d\n", newBag.id, newBag.owner, bagCount);
            sem_post(&baggageSemaphore);
        } else {
            printf("Baggage queue is full! Current count: %d\n", bagCount);
        }

        pthread_mutex_unlock(&baggageMutex);
        sleep(rand() % 5 + 1);  // Simulate random generation time
    }
    return NULL;
}

int main() {
    pthread_t conveyors[MAX_CONVEYORS];
    pthread_t generator;
    int conveyorIds[MAX_CONVEYORS];

    // Initialize semaphores and mutex
    sem_init(&baggageSemaphore, 0, 0);
    pthread_mutex_init(&baggageMutex, NULL);
    
    srand(time(NULL));  // Seed for random number generation

    // Create conveyor threads
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        conveyorIds[i] = i + 1;  // Conveyor IDs start from 1
        pthread_create(&conveyors[i], NULL, conveyorBelt, &conveyorIds[i]);
    }

    // Create baggage generator thread
    pthread_create(&generator, NULL, baggageGenerator, NULL);

    // Join conveyor threads (not typically reached in this infinite loop example)
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        pthread_join(conveyors[i], NULL);
    }
    pthread_join(generator, NULL);

    // Clean up resources
    sem_destroy(&baggageSemaphore);
    pthread_mutex_destroy(&baggageMutex);

    return 0;
}