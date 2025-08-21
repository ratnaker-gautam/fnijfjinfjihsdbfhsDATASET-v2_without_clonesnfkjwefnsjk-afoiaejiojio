//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define NUM_OF_BAGGAGE_HANDLERS 3

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE];
int baggageCount = 0;
sem_t emptyBags;
sem_t filledBags;
pthread_mutex_t mutex;

void* baggageHandler(void* arg) {
    int handlerId = *(int*)arg;
    while (1) {
        sem_wait(&filledBags); // Wait for baggage to process
        pthread_mutex_lock(&mutex); // Lock the critical section

        // Process the baggage
        Baggage bag = baggageQueue[0];
        for (int i = 0; i < baggageCount - 1; i++) {
            baggageQueue[i] = baggageQueue[i + 1]; // Shift baggage
        }
        baggageCount--;
        printf("Handler %d is processing baggage ID: %d with weight: %d\n", handlerId, bag.id, bag.weight);

        pthread_mutex_unlock(&mutex); // Unlock the critical section
        sem_post(&emptyBags); // Signal that space is available
        sleep((rand() % 3) + 1); // Simulate time spent handling baggage
    }
}

void* baggageAdder(void* arg) {
    int baggageId = 1;
    while (1) {
        sem_wait(&emptyBags); // Wait for space in the queue
        pthread_mutex_lock(&mutex); // Lock the critical section

        // Add new baggage
        Baggage newBaggage;
        newBaggage.id = baggageId++;
        newBaggage.weight = (rand() % 20) + 1; // Random weight between 1-20
        baggageQueue[baggageCount++] = newBaggage;
        printf("New baggage added: ID %d, Weight %d\n", newBaggage.id, newBaggage.weight);

        pthread_mutex_unlock(&mutex); // Unlock the critical section
        sem_post(&filledBags); // Signal that there is baggage to handle
        sleep((rand() % 3) + 1); // Simulate time to add baggage
    }
}

int main() {
    srand(time(NULL));

    sem_init(&emptyBags, 0, MAX_BAGGAGE); // Initialize max count of baggage
    sem_init(&filledBags, 0, 0); // Initialize count of filled baggage
    pthread_mutex_init(&mutex, NULL); // Initialize mutex

    pthread_t handlers[NUM_OF_BAGGAGE_HANDLERS];
    int handlerIds[NUM_OF_BAGGAGE_HANDLERS];

    // Create baggage handlers
    for (int i = 0; i < NUM_OF_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1; // Handler IDs start from 1
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }

    // Add baggage continuously
    baggageAdder(NULL);

    // Wait for threads to finish (they won't, in this case)
    for (int i = 0; i < NUM_OF_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    sem_destroy(&emptyBags);
    sem_destroy(&filledBags);
    pthread_mutex_destroy(&mutex);

    return 0;
}