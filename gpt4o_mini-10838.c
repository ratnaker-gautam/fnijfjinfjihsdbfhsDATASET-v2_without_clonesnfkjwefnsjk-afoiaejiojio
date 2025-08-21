//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_BAGGAGE_WORKERS 2

typedef struct {
    int bag_id;
    int weight;
} Baggage;

Baggage baggageQueue[MAX_BAGS];
int queueCount = 0;
pthread_mutex_t queueMutex;
sem_t emptySlots;
sem_t fullSlots;

void* baggageProducer(void* arg) {
    for (int i = 0; i < MAX_BAGS; i++) {
        Baggage newBag;
        newBag.bag_id = i + 1;
        newBag.weight = (rand() % 20) + 1;  // Weight from 1 to 20kg
        
        sem_wait(&emptySlots);
        pthread_mutex_lock(&queueMutex);

        baggageQueue[queueCount++] = newBag;
        printf("Produced Bag ID: %d, Weight: %dkg\n", newBag.bag_id, newBag.weight);

        pthread_mutex_unlock(&queueMutex);
        sem_post(&fullSlots);

        sleep(rand() % 3);  // Simulate time taken to produce a bag
    }
    return NULL;
}

void* baggageConsumer(void* arg) {
    while (1) {
        sem_wait(&fullSlots);
        pthread_mutex_lock(&queueMutex);

        if (queueCount <= 0) {
            pthread_mutex_unlock(&queueMutex);
            sem_post(&fullSlots);
            break;  // Exit if no bags left
        }

        Baggage bag = baggageQueue[--queueCount];
        printf("Consumed Bag ID: %d, Weight: %dkg\n", bag.bag_id, bag.weight);

        pthread_mutex_unlock(&queueMutex);
        sem_post(&emptySlots);

        sleep(rand() % 3);  // Simulate time taken to process a bag
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_BAGGAGE_WORKERS];
    pthread_t consumers[NUM_CONVEYORS];

    pthread_mutex_init(&queueMutex, NULL);
    sem_init(&emptySlots, 0, MAX_BAGS);
    sem_init(&fullSlots, 0, 0);

    srand(time(NULL));

    for (int i = 0; i < NUM_BAGGAGE_WORKERS; i++) {
        pthread_create(&producers[i], NULL, baggageProducer, NULL);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&consumers[i], NULL, baggageConsumer, NULL);
    }

    for (int i = 0; i < NUM_BAGGAGE_WORKERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Signal consumers to exit
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_post(&fullSlots);
    }

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(consumers[i], NULL);
    }

    sem_destroy(&emptySlots);
    sem_destroy(&fullSlots);
    pthread_mutex_destroy(&queueMutex);

    printf("Baggage handling simulation complete.\n");
    return 0;
}