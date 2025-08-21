//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: asynchronous
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <signal.h>

#define WAREHOUSE_SIZE 100
#define NUM_PRODUCERS 10
#define NUM_CONSUMERS 5

sem_t sem_empty;                                 // Semaphore for empty slots in the warehouse
sem_t sem_full;                                  // Semaphore for full slots in the warehouse
int warehouse[WAREHOUSE_SIZE];                  // Warehouse array
int in = 0, out = 0;                             // Index of the first empty and full slot

void *producer(void *args) {
    while (1) {
        sleep(rand() % 5);                      // Producer takes a nap
        sem_wait(&sem_empty);                     // Wait for an empty slot
        warehouse[in] = rand() % 100;            // Produce an item
        printf("Producer produced item %d\n", warehouse[in]);
        in = (in + 1) % WAREHOUSE_SIZE;        // Increment the index of the first empty slot
        sem_post(&sem_full);                     // Signal that a slot is full
    }
    return NULL;
}

void *consumer(void *args) {
    while (1) {
        sleep(rand() % 5);                      // Consumer takes a nap
        sem_wait(&sem_full);                      // Wait for a full slot
        printf("Consumer consumed item %d\n", warehouse[out]);
        warehouse[out] = 0;                     // Consume the item
        out = (out + 1) % WAREHOUSE_SIZE;       // Increment the index of the first full slot
        sem_post(&sem_empty);                    // Signal that a slot is empty
    }
    return NULL;
}

void sigint_handler(int signum) {
    exit(0);
}

int main() {
    pthread_t producer_threads[NUM_PRODUCERS];
    pthread_t consumer_threads[NUM_CONSUMERS];
    
    sem_init(&sem_empty, 0, WAREHOUSE_SIZE);
    sem_init(&sem_full, 0, 0);
    
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_create(&producer_threads[i], NULL, producer, NULL);
    }
    
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&consumer_threads[i], NULL, consumer, NULL);
    }
    
    signal(SIGINT, sigint_handler);
    
    while (1) {
        sleep(1);
    }
    
    return 0;
}