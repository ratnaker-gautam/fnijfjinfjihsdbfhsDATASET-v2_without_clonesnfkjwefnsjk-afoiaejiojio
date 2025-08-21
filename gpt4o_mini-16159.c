//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE_CLAIMS 3
#define NUM_BAGGAGE_HANDLERS 2
#define MAX_BAGGAGE_IN_QUEUE 10

sem_t baggageQueueSem;
pthread_mutex_t baggageQueueMutex;

typedef struct {
    int id;
    char *content;
} Baggage;

Baggage baggageQueue[MAX_BAGGAGE_IN_QUEUE];
int baggageCount = 0;

void* baggageHandler(void* arg) {
    int handlerId = *(int*)arg;
    while (1) {
        sem_wait(&baggageQueueSem); // Wait until there's baggage to claim
        pthread_mutex_lock(&baggageQueueMutex); // Lock the queue for thread-safe access

        if (baggageCount > 0) {
            Baggage baggage = baggageQueue[--baggageCount];
            printf("Handler %d is processing baggage ID: %d (Content: %s)\n", handlerId, baggage.id, baggage.content);
            // Simulate baggage processing time
            sleep(rand() % 3 + 1);
            printf("Handler %d has finished processing baggage ID: %d\n", handlerId, baggage.id);
        }

        pthread_mutex_unlock(&baggageQueueMutex); // Unlock the queue
    }
    return NULL;
}

void* baggageGenerator(void* arg) {
    // Generate baggage items
    int baggageId = 1;
    while (1) {
        pthread_mutex_lock(&baggageQueueMutex); // Lock the queue for thread-safe access

        if (baggageCount < MAX_BAGGAGE_IN_QUEUE) {
            Baggage baggage;
            baggage.id = baggageId++;
            baggage.content = "Clothes"; // Example baggage content
            baggageQueue[baggageCount++] = baggage;
            printf("New baggage ID: %d added to the queue\n", baggage.id);
            sem_post(&baggageQueueSem); // Signal that a new baggage is available
        }

        pthread_mutex_unlock(&baggageQueueMutex); // Unlock the queue
        sleep(rand() % 3 + 1); // Generate baggage at random intervals
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    // Initialize mutex and semaphore
    pthread_mutex_init(&baggageQueueMutex, NULL);
    sem_init(&baggageQueueSem, 0, 0);

    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t generator;

    // Create baggage handler threads
    int handlerIds[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }

    // Create baggage generator thread
    pthread_create(&generator, NULL, baggageGenerator, NULL);

    // Join threads (this will run indefinitely in this simulated environment)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    pthread_join(generator, NULL);
    
    // Cleanup resources
    sem_destroy(&baggageQueueSem);
    pthread_mutex_destroy(&baggageQueueMutex);
    
    return 0;
}