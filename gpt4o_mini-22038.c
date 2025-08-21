//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_ITEMS 5
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

sem_t empty; // Semaphore to count empty slots
sem_t full;  // Semaphore to count full slots
pthread_mutex_t mutex; // Mutex for critical section

int buffer[MAX_ITEMS]; // Shared buffer
int in = 0; // Next empty slot
int out = 0; // Next full slot

void *producer(void *param) {
    int item;
    for (int i = 0; i < 10; i++) {
        item = rand() % 100; // Produce a random item

        sem_wait(&empty); // Wait for an empty slot
        pthread_mutex_lock(&mutex); // Enter critical section

        // Produce the item and add it to the buffer
        buffer[in] = item;
        printf("Producer %ld produced item %d at position %d\n", (long)param, item, in);
        in = (in + 1) % MAX_ITEMS; // Move to the next slot

        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&full); // Signal that a new item is available

        sleep(rand() % 3); // Simulate time taken to produce an item
    }
    return NULL;
}

void *consumer(void *param) {
    int item;
    for (int i = 0; i < 10; i++) {
        sem_wait(&full); // Wait for a full slot
        pthread_mutex_lock(&mutex); // Enter critical section

        // Consume the item from the buffer
        item = buffer[out];
        printf("Consumer %ld consumed item %d from position %d\n", (long)param, item, out);
        out = (out + 1) % MAX_ITEMS; // Move to the next slot

        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&empty); // Signal that an empty slot is available

        sleep(rand() % 3); // Simulate time taken to consume an item
    }
    return NULL;
}

int main() {
    pthread_t producers[NUM_PRODUCERS], consumers[NUM_CONSUMERS];
    srand(time(NULL));
    
    // Initialize semaphores and mutex
    sem_init(&empty, 0, MAX_ITEMS);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create producer threads
    for (long i = 0; i < NUM_PRODUCERS; i++) {
        pthread_create(&producers[i], NULL, producer, (void *)i);
    }

    // Create consumer threads
    for (long i = 0; i < NUM_CONSUMERS; i++) {
        pthread_create(&consumers[i], NULL, consumer, (void *)i);
    }

    // Wait for producers to finish
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(producers[i], NULL);
    }

    // Wait for consumers to finish
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    printf("All producers and consumers finished their tasks! 🎉\n");

    return 0;
}