//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGGAGE 10
#define NUM_CONVEYORS 3
#define NUM_LOADED_BAGS 5
#define EMPTY -1

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggageQueue[NUM_BAGGAGE];
int conveyorBelt[NUM_CONVEYORS];
sem_t emptySlots;
sem_t filledSlots;

void* loadingBaggage(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        Baggage b;
        b.id = i;
        b.weight = rand() % 20 + 1; // Random weight between 1 and 20
        sem_wait(&emptySlots); // Wait for an empty conveyor space
        printf("Loading baggage %d with weight %d kg\n", b.id, b.weight);
        conveyorBelt[i % NUM_CONVEYORS] = b.weight; // Load baggage
        baggageQueue[i] = b; // Store in queue
        printf("Baggage %d loaded on conveyor %d\n", b.id, i % NUM_CONVEYORS);
        sem_post(&filledSlots); // Signal that a baggage is loaded
        sleep(rand() % 2); // Random loading time
    }
    return NULL;
}

void* unloadingBaggage(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        sem_wait(&filledSlots); // Wait for a filled conveyor
        int conveyorIndex = i % NUM_CONVEYORS;
        int weight = conveyorBelt[conveyorIndex];
        
        printf("Unloading baggage from conveyor %d with weight %d kg\n", conveyorIndex, weight);
        if (weight != EMPTY) {
            printf("Baggage %d unloaded successfully!\n", i);
            conveyorBelt[conveyorIndex] = EMPTY; // Clear the conveyor
        }
        sem_post(&emptySlots); // Signal that a space is free
        sleep(rand() % 2); // Random unloading time
    }
    return NULL;
}

int main() {
    pthread_t loaderThread, unloaderThread;

    sem_init(&emptySlots, 0, NUM_CONVEYORS); // Initialize semaphore for empty slots
    sem_init(&filledSlots, 0, 0); // Initialize semaphore for filled slots

    // Initialize conveyer belts to EMPTY
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorBelt[i] = EMPTY;
    }

    // Create loading and unloading threads
    pthread_create(&loaderThread, NULL, loadingBaggage, NULL);
    pthread_create(&unloaderThread, NULL, unloadingBaggage, NULL);

    // Wait for threads to finish
    pthread_join(loaderThread, NULL);
    pthread_join(unloaderThread, NULL);

    // Cleanup semaphores
    sem_destroy(&emptySlots);
    sem_destroy(&filledSlots);

    printf("All baggage has been loaded and unloaded. Simulation complete!\n");
    return 0;
}