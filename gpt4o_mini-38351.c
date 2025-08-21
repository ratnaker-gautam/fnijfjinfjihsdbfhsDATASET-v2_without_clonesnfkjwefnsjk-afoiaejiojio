//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_WORKERS 3

sem_t empty;
sem_t full;
pthread_mutex_t mutex;

int baggageQueue[MAX_BAGS];
int in = 0;
int out = 0;

void* baggageProducer(void* arg);
void* baggageConsumer(void* arg);
void processBaggage(int baggageId);

int main() {
    pthread_t producers[NUM_WORKERS];
    pthread_t consumers[NUM_WORKERS];

    // Initialize semaphores and mutex
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);

    // Start producer threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&producers[i], NULL, baggageProducer, NULL);
    }

    // Start consumer threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&consumers[i], NULL, baggageConsumer, NULL);
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(producers[i], NULL);
        pthread_join(consumers[i], NULL);
    }

    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);

    return 0;
}

void* baggageProducer(void* arg) {
    for (int i = 0; i < 20; i++) { // Produce 20 bags
        int baggageId = rand() % 100; // Random ID for each bag
        sem_wait(&empty); // Wait if no empty slots
        pthread_mutex_lock(&mutex); // Lock critical section

        baggageQueue[in] = baggageId; // Add baggage to the queue
        printf("Produced baggage %d\n", baggageId);
        in = (in + 1) % MAX_BAGS; // Circular queue logic

        pthread_mutex_unlock(&mutex); // Unlock critical section
        sem_post(&full); // Indicate a new bag is available

        sleep(rand() % 2); // Simulate time delay for producing
    }
    return NULL;
}

void* baggageConsumer(void* arg) {
    for (int i = 0; i < 20; i++) { // Consume 20 bags
        sem_wait(&full); // Wait if no bags are available
        pthread_mutex_lock(&mutex); // Lock critical section

        int baggageId = baggageQueue[out]; // Get baggage from the queue
        printf("Consumed baggage %d\n", baggageId);
        out = (out + 1) % MAX_BAGS; // Circular queue logic

        pthread_mutex_unlock(&mutex); // Unlock critical section
        sem_post(&empty); // Indicate a space is available

        processBaggage(baggageId); // Process the consumed baggage
    }
    return NULL;
}

void processBaggage(int baggageId) {
    // Simulate a paranoid processing time
    printf("Processing baggage %d... Double-checking...\n", baggageId);
    sleep(rand() % 3); // Random time to mimic processing
    printf("Baggage %d has been processed!\n", baggageId);
}