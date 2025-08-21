//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10

typedef struct {
    int id;
    int weight; // weight of the baggage
} Baggage;

Baggage baggageQueue[NUM_BAGS];
int queueIndex = 0;

sem_t semaphore;
pthread_mutex_t mutex;

void* baggageHandler(void* arg) {
    int handlerID = *((int*)arg);
    while (1) {
        sem_wait(&semaphore); // Wait for a bag to be available
        pthread_mutex_lock(&mutex);
        
        if (queueIndex == 0) {
            pthread_mutex_unlock(&mutex);
            sem_post(&semaphore); // Release semaphore if no bags
            break;
        }

        Baggage bag = baggageQueue[--queueIndex];
        printf("Handler %d is processing bag id: %d with weight: %d kg\n", 
                handlerID, bag.id, bag.weight);
        
        pthread_mutex_unlock(&mutex);
        sleep(1); // Simulate time taken to handle baggage
    }
    return NULL;
}

void* baggageGenerator(void* arg) {
    for (int i = 0; i < NUM_BAGS; i++) {
        sleep(rand() % 3);  // Simulate time taken to generate a bag
        Baggage bag;
        bag.id = i + 1;
        bag.weight = rand() % 20 + 1; // Random weight between 1 and 20 kg

        pthread_mutex_lock(&mutex);
        if (queueIndex < NUM_BAGS) {
            baggageQueue[queueIndex++] = bag;
            printf("Generated bag id: %d with weight: %d kg\n", bag.id, bag.weight);
            sem_post(&semaphore); // Signal that there is new baggage available
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t generator;

    // Initialize semaphore and mutex
    sem_init(&semaphore, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    int handlerIDs[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIDs[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIDs[i]);
    }

    pthread_create(&generator, NULL, baggageGenerator, NULL);
    pthread_join(generator, NULL); // Wait for the baggage generator to finish

    // Signal handlers to finish processing remaining bags
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        sem_post(&semaphore); // Post to ensure handlers exit
    }

    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    sem_destroy(&semaphore);
    pthread_mutex_destroy(&mutex);
    
    printf("All bags processed. Simulation finished.\n");
    
    return 0;
}