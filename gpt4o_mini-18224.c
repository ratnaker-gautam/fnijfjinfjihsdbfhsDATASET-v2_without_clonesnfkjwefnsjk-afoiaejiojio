//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 10
#define NUM_CONVEYORS 3
#define NUM_HANDLERS 2

typedef struct {
    int id;
    int weight;
} Bag;

Bag baggage[MAX_BAGS];
sem_t conveyor_belt[NUM_CONVEYORS];
pthread_mutex_t mutex;

int total_bags = 0;

void* producer(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        if (total_bags < MAX_BAGS) {
            Bag new_bag;
            new_bag.id = total_bags + 1;
            new_bag.weight = (rand() % 20) + 1; // Random weight between 1 and 20
            baggage[total_bags] = new_bag;
            printf("Produced Bag ID: %d, Weight: %d\n", new_bag.id, new_bag.weight);
            total_bags++;
            pthread_mutex_unlock(&mutex);
            sleep(rand() % 3 + 1); // Sleep for 1-3 seconds
        } else {
            pthread_mutex_unlock(&mutex);
            sleep(1); // Sleep if the bags are full
        }
    }
}

void* consumer(void* arg) {
    int handler_id = *(int*)arg;

    while (1) {
        for (int i = 0; i < NUM_CONVEYORS; i++) {
            if (sem_trywait(&conveyor_belt[i]) == 0) {
                pthread_mutex_lock(&mutex);
                if (total_bags > 0) {
                    Bag bag = baggage[--total_bags];
                    printf("Handler %d is processing Bag ID: %d, Weight: %d\n", handler_id, bag.id, bag.weight);
                    pthread_mutex_unlock(&mutex);
                    sleep(rand() % 3 + 1); // Simulate time taken to process the bag
                } else {
                    pthread_mutex_unlock(&mutex);
                }
                sem_post(&conveyor_belt[i]);
                break;
            }
            // Yield to allow other handlers to process
            usleep(200000); // 200ms
        }
    }
}

int main() {
    srand(time(NULL));
    pthread_t producers[1];
    pthread_t consumers[NUM_HANDLERS];
    int handler_ids[NUM_HANDLERS];

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize semaphores
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_init(&conveyor_belt[i], 0, 1); // 1 access per conveyor
    }

    // Create producer thread
    pthread_create(&producers[0], NULL, producer, NULL);

    // Create consumer threads
    for (int i = 0; i < NUM_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&consumers[i], NULL, consumer, &handler_ids[i]);
    }

    // Join threads (in real usage, you might want to add a mechanism to terminate)
    pthread_join(producers[0], NULL);
    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Clean up resources
    pthread_mutex_destroy(&mutex);
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sem_destroy(&conveyor_belt[i]);
    }

    return 0;
}