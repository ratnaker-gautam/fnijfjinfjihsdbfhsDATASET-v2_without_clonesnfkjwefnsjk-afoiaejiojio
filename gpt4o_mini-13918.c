//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGGAGE 10
#define NUM_CONVEYORS 3
#define NUM_BAGGAGE_HANDLERS 2

sem_t sem_baggage_space;
sem_t sem_baggage_count;
pthread_mutex_t mutex;

typedef struct {
    int id;
    int weight;
} Baggage;

Baggage baggage_queue[MAX_BAGGAGE];
int baggage_count = 0;

void* baggage_supplier(void* arg) {
    while (1) {
        sleep(rand() % 3 + 1);
        
        // Create a random baggage
        Baggage new_baggage;
        new_baggage.id = rand() % 1000;
        new_baggage.weight = rand() % 30 + 1; // weight between 1 to 30 kg
        
        // Wait for space in the queue
        sem_wait(&sem_baggage_space);
        pthread_mutex_lock(&mutex);
        
        // Add baggage to the queue
        baggage_queue[baggage_count++] = new_baggage;
        printf("Supplier: Added baggage ID %d, Weight %d kg\n", new_baggage.id, new_baggage.weight);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&sem_baggage_count);
    }
}

void* baggage_handler(void* arg) {
    while (1) {
        // Wait for baggage to process
        sem_wait(&sem_baggage_count);
        pthread_mutex_lock(&mutex);
        
        // Process a baggage
        Baggage baggage = baggage_queue[--baggage_count];
        printf("Handler %lu: Processing baggage ID %d, Weight %d kg\n", pthread_self(), baggage.id, baggage.weight);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&sem_baggage_space);
        
        // Simulate time taken to handle baggage
        sleep(rand() % 4 + 1);
        printf("Handler %lu: Finished baggage ID %d\n", pthread_self(), baggage.id);
    }
}

int main() {
    srand(time(NULL));
    
    sem_init(&sem_baggage_space, 0, MAX_BAGGAGE);
    sem_init(&sem_baggage_count, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t suppliers[NUM_CONVEYORS];
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    
    // Create suppliers
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_create(&suppliers[i], NULL, baggage_supplier, NULL);
    }
    
    // Create handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, NULL);
    }
    
    // Wait for the threads to finish (not going to happen in this simulation)
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        pthread_join(suppliers[i], NULL);
    }
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    
    // Cleanup
    sem_destroy(&sem_baggage_space);
    sem_destroy(&sem_baggage_count);
    pthread_mutex_destroy(&mutex);
    
    return 0;
}