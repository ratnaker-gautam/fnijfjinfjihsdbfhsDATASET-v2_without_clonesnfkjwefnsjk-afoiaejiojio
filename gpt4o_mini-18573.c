//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3

sem_t emptyBags;
sem_t fullBags;
pthread_mutex_t bagsMutex;
int bagCount = 0;

typedef struct {
    int bagID;
    int destination;
} Bag;

Bag baggageQueue[MAX_BAGS];

void* createBaggage(void* arg) {
    int bagID = 0;
    while (1) {
        sem_wait(&emptyBags);
        pthread_mutex_lock(&bagsMutex);

        bagID++;
        int destination = rand() % 100; // Random destination between 0-99
        baggageQueue[bagCount].bagID = bagID;
        baggageQueue[bagCount].destination = destination;
        printf("Baggage %d created for destination %d\n", bagID, destination);
        bagCount++;

        pthread_mutex_unlock(&bagsMutex);
        sem_post(&fullBags);
        sleep(rand() % 3 + 1); // Sleep for 1 to 3 seconds before creating next bag
    }
}

void* manageConveyorBelt(void* arg) {
    int conveyorID = *(int*)arg;
    while (1) {
        sem_wait(&fullBags);
        pthread_mutex_lock(&bagsMutex);

        if (bagCount > 0) {
            bagCount--;
            Bag bag = baggageQueue[bagCount];
            printf("Conveyor %d processing Bag %d for destination %d\n", conveyorID, bag.bagID, bag.destination);
            pthread_mutex_unlock(&bagsMutex);
            sem_post(&emptyBags);
            sleep(rand() % 2 + 1); // Sleep for 1 to 2 seconds for processing
        } else {
            pthread_mutex_unlock(&bagsMutex);
        }
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    pthread_t baggageThread;
    pthread_t conveyorThreads[NUM_CONVEYORS];
    int conveyorIDs[NUM_CONVEYORS];

    sem_init(&emptyBags, 0, MAX_BAGS);
    sem_init(&fullBags, 0, 0);
    pthread_mutex_init(&bagsMutex, NULL);

    pthread_create(&baggageThread, NULL, createBaggage, NULL);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorIDs[i] = i + 1; // Conveyor IDs starting from 1
        pthread_create(&conveyorThreads[i], NULL, manageConveyorBelt, (void*)&conveyorIDs[i]);
    }

    pthread_join(baggageThread, NULL); // Main thread waits for the baggage thread

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(conveyorThreads[i], NULL); // Main thread waits for all conveyor threads
    }

    sem_destroy(&emptyBags);
    sem_destroy(&fullBags);
    pthread_mutex_destroy(&bagsMutex);
    
    return 0;
}