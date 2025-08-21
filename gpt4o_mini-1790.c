//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define MAX_BAGS 10
#define BAGS_TO_PROCESS 30

sem_t emptyBags;             // Semaphore to track empty baggage slots
sem_t fullBags;              // Semaphore to track filled baggage slots
pthread_mutex_t lock;        // Mutex for critical section access

int baggageQueue[MAX_BAGS];  // Baggage storage space
int in = 0;                  // Index for incoming baggage
int out = 0;                 // Index for outgoing baggage
int count = 0;               // Current count of baggage

void* baggage_producer(void* arg) {
    for (int i = 0; i < BAGS_TO_PROCESS; i++) {
        int baggageID = rand() % 1000;
        
        sem_wait(&emptyBags); // Wait for an empty spot
        pthread_mutex_lock(&lock); // Lock the critical section

        baggageQueue[in] = baggageID; // Place the baggage in the queue
        printf("Producer added baggage ID: %d\n", baggageID);
        in = (in + 1) % MAX_BAGS; // Circular increment
        count++; // Increase the count of baggage

        pthread_mutex_unlock(&lock); // Unlock the critical section
        sem_post(&fullBags); // Signal that there is a new baggage
        sleep(rand() % 2); // Simulate time taken to add baggage
    }
    
    return NULL;
}

void* baggage_consumer(void* arg) {
    for (int i = 0; i < BAGS_TO_PROCESS / NUM_BAGGAGE_HANDLERS; i++) {
        sem_wait(&fullBags); // Wait for a filled spot
        pthread_mutex_lock(&lock); // Lock the critical section

        int baggageID = baggageQueue[out]; // Remove baggage from the queue
        printf("Handler [%ld] processed baggage ID: %d\n", (long)arg, baggageID);
        out = (out + 1) % MAX_BAGS; // Circular increment
        count--; // Decrease the count of baggage

        pthread_mutex_unlock(&lock); // Unlock the critical section
        sem_post(&emptyBags); // Signal that there is an empty spot
        sleep(rand() % 3); // Simulate time taken to process baggage
    }

    return NULL;
}

int main() {
    pthread_t producers[1];
    pthread_t consumers[NUM_BAGGAGE_HANDLERS];

    // Initialize semaphores and mutex
    sem_init(&emptyBags, 0, MAX_BAGS);
    sem_init(&fullBags, 0, 0);
    pthread_mutex_init(&lock, NULL);

    // Create baggage producer thread
    pthread_create(&producers[0], NULL, baggage_producer, NULL);
    
    // Create baggage consumer threads
    for (long i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&consumers[i], NULL, baggage_consumer, (void*)i);
    }

    // Wait for producer to finish
    pthread_join(producers[0], NULL);

    // Wait for all consumers to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(consumers[i], NULL);
    }

    // Clean up resources
    sem_destroy(&emptyBags);
    sem_destroy(&fullBags);
    pthread_mutex_destroy(&lock);

    printf("All baggage processed successfully!\n");
    return 0;
}