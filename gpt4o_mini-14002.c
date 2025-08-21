//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_BAGGAGE_HANDLERS 3

sem_t emptyBags; // Semaphore for empty baggage slots
sem_t fullBags;  // Semaphore for full baggage
pthread_mutex_t mutex; // Mutex for critical section

int baggageQueue[MAX_BAGS]; // Queue to hold baggage IDs
int in = 0; // Index for incoming baggage
int out = 0; // Index for outgoing baggage
int totalBags = 0; // Total bags processed

void* baggageHandler(void* id) {
    int handlerId = *((int*)id);
    while (1) {
        sem_wait(&fullBags); // Wait for a full baggage
        pthread_mutex_lock(&mutex); // Enter critical section
        
        int bagId = baggageQueue[out]; // Remove baggage from the queue
        out = (out + 1) % MAX_BAGS; // Update the queue index
        totalBags--;
        
        printf("Handler %d processing bag ID: %d\n", handlerId, bagId);
        
        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&emptyBags); // Signal that an empty slot is available
        
        usleep(rand() % 1000000); // Simulate time for processing each bag
    }
    return NULL;
}

void* baggageProducer(void* arg) {
    int bagId = 1;
    while (1) {
        sem_wait(&emptyBags); // Wait for an empty baggage slot
        pthread_mutex_lock(&mutex); // Enter critical section
        
        baggageQueue[in] = bagId; // Add bag to the queue
        printf("Produced bag ID: %d\n", bagId);
        in = (in + 1) % MAX_BAGS; // Update the queue index
        totalBags++;
        bagId++;
        
        pthread_mutex_unlock(&mutex); // Exit critical section
        sem_post(&fullBags); // Signal that there is a full baggage
        
        usleep(rand() % 1000000); // Simulate time for creating each bag
    }
    return NULL;
}

int main() {
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t producer;
    
    // Initialize semaphores
    sem_init(&emptyBags, 0, MAX_BAGS); // Initially, all baggage slots are empty
    sem_init(&fullBags, 0, 0); // Initially, there are no full baggage
    pthread_mutex_init(&mutex, NULL); // Initialize mutex
    
    // Create baggage handler threads
    int handlerIds[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handlerIds[i] = i + 1; // Assign unique ID
        pthread_create(&handlers[i], NULL, baggageHandler, &handlerIds[i]);
    }
    
    // Create baggage producer thread
    pthread_create(&producer, NULL, baggageProducer, NULL);
    
    // Join threads (not necessary, but to avoid zombie processes)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    pthread_join(producer, NULL);
    
    // Clean up
    sem_destroy(&emptyBags);
    sem_destroy(&fullBags);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}