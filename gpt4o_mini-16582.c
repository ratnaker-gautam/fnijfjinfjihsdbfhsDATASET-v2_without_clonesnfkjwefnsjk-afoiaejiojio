//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGGAGE_ITEMS 10

// Baggage Item structure
typedef struct {
    int id;
    int weight;
} BaggageItem;

// Global variables
BaggageItem baggageQueue[NUM_BAGGAGE_ITEMS];
int front = 0, rear = 0;
sem_t empty, full;
pthread_mutex_t mutex;

// Function to generate random baggage item
BaggageItem createBaggage(int id) {
    BaggageItem item;
    item.id = id;
    item.weight = rand() % 51 + 10; // Weight between 10 and 60
    return item;
}

// Function for baggage handler to process baggage
void* baggageHandler(void* arg) {
    int handlerId = *((int*)arg);
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);

        // Process the baggage item
        BaggageItem item = baggageQueue[front];
        front = (front + 1) % NUM_BAGGAGE_ITEMS;
        printf("Handler %d processed baggage ID: %d, Weight: %d kg\n", handlerId, item.id, item.weight);

        pthread_mutex_unlock(&mutex);
        sem_post(&empty);

        // Simulate processing time
        sleep(rand() % 3 + 1); // Sleep for 1 to 3 seconds
    }
    return NULL;
}

// Function to simulate incoming baggage
void* baggageProducer(void* arg) {
    for (int i = 0; i < NUM_BAGGAGE_ITEMS; i++) {
        sleep(rand() % 2 + 1); // New baggage every 1 to 2 seconds
        BaggageItem item = createBaggage(i + 1);
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);

        // Add baggage to queue
        baggageQueue[rear] = item;
        rear = (rear + 1) % NUM_BAGGAGE_ITEMS;
        printf("Produced baggage ID: %d, Weight: %d kg\n", item.id, item.weight);

        pthread_mutex_unlock(&mutex);
        sem_post(&full);
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS], producer;
    int handlerIds[NUM_BAGGAGE_HANDLERS];

    // Initialize semaphores
    sem_init(&empty, 0, NUM_BAGGAGE_ITEMS);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Create baggage handler threads
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }

    // Create baggage producer thread
    pthread_create(&producer, NULL, baggageProducer, NULL);

    // Wait for producer thread to finish
    pthread_join(producer, NULL);

    // Cancel handler threads (in a real application, we would have a better termination condition)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_cancel(handlers[i]);
        pthread_join(handlers[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    return 0;
}