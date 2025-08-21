//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <string.h>

#define NUM_CONVEYORS 3
#define NUM_BAGGAGE 10

sem_t availableBaggage;
sem_t availableConveyor[NUM_CONVEYORS];
pthread_mutex_t mutex;

typedef struct {
    int id;
    char description[50];
} Baggage;

Baggage baggage[NUM_BAGGAGE];

void* baggageProducer(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE; i++) {
        // Create baggage
        baggage[i].id = i + 1;
        sprintf(baggage[i].description, "Baggage %d", baggage[i].id);

        // Wait for available slot
        sem_wait(&availableBaggage);
        
        // Lock mutex to print
        pthread_mutex_lock(&mutex);
        printf("Produced: %s\n", baggage[i].description);
        pthread_mutex_unlock(&mutex);

        // Simulating baggage preparation delay
        sleep(rand() % 3 + 1);

        // Signal for available baggage
        sem_post(&availableBaggage);
    }
    return NULL;
}

void* baggageHandler(void* arg) {
    int conveyorId = *(int*)arg;

    while (1) {
        // Wait for an available baggage
        sem_wait(&availableBaggage);

        // Lock mutex to process baggage
        pthread_mutex_lock(&mutex);
        printf("Conveyor %d is processing baggage...\n", conveyorId + 1);
        sleep(rand() % 4 + 2);  // Simulating baggage processing time
        printf("Conveyor %d finished processing baggage.\n", conveyorId + 1);
        pthread_mutex_unlock(&mutex);

        // Signal that this conveyor is done
        sem_post(&availableConveyor[conveyorId]);
        
        // Simulated delay between handling bags
        sleep(1);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize semaphores and mutex
    sem_init(&availableBaggage, 0, 1);  // 1 baggage can be produced at a time
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&availableConveyor[i], 0, 1); // conveyor is available to process
    }
    pthread_mutex_init(&mutex, NULL);

    pthread_t producerThread;
    pthread_t handlerThreads[NUM_CONVEYORS];
    int conveyorIds[NUM_CONVEYORS];

    // Create producer thread
    pthread_create(&producerThread, NULL, baggageProducer, NULL);

    // Create handler threads
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyorIds[i] = i; // Pass conveyor ID to thread
        pthread_create(&handlerThreads[i], NULL, baggageHandler, &conveyorIds[i]);
    }

    // Join producer thread
    pthread_join(producerThread, NULL);

    // Join handler threads (this will run indefinitely)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(handlerThreads[i], NULL);
    }

    // Cleanup semaphores and mutex (won't actually reach here in current structure)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&availableConveyor[i]);
    }
    sem_destroy(&availableBaggage);
    pthread_mutex_destroy(&mutex);

    return 0;
}