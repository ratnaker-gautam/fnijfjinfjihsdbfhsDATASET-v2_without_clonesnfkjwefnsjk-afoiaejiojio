//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10
#define MAX_BAGGAGE_CAPACITY 5

sem_t baggage_area;
pthread_mutex_t luggage_mutex = PTHREAD_MUTEX_INITIALIZER;

typedef struct {
    int bag_id;
    int weight;
} Baggage;

Baggage baggage_queue[NUM_BAGS];
int baggage_count = 0;

void* baggage_handler(void* arg) {
    int handler_id = *((int*)arg);
    while (1) {
        sem_wait(&baggage_area);
        
        pthread_mutex_lock(&luggage_mutex);
        if (baggage_count > 0) {
            Baggage current_bag = baggage_queue[--baggage_count];
            printf("Handler %d is processing bag ID %d with weight %d kg.\n", handler_id, current_bag.bag_id, current_bag.weight);
            pthread_mutex_unlock(&luggage_mutex);
            
            // Simulate processing time
            sleep(rand() % 3 + 1);
            printf("Handler %d finished processing bag ID %d.\n", handler_id, current_bag.bag_id);
        } else {
            pthread_mutex_unlock(&luggage_mutex);
        }
        
        sem_post(&baggage_area);
        sleep(1); // Simulate time between baggage handling
    }
    return NULL;
}

void* baggage_arrival(void* arg) {
    for (int i = 0; i < NUM_BAGS; i++) {
        sleep(rand() % 2 + 1); // Simulate time between arrival of bags
        Baggage new_bag = { .bag_id = i + 1, .weight = rand() % 20 + 1 };
        
        pthread_mutex_lock(&luggage_mutex);
        if (baggage_count < MAX_BAGGAGE_CAPACITY) {
            baggage_queue[baggage_count++] = new_bag;
            printf("New bag arrived: ID %d, Weight %d kg.\n", new_bag.bag_id, new_bag.weight);
        } else {
            printf("Baggage area full! Bag ID %d was not added.\n", new_bag.bag_id);
        }
        pthread_mutex_unlock(&luggage_mutex);
        
        // Signal baggage handlers
        sem_post(&baggage_area);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    pthread_t arrival_thread;

    // Initialize the semaphore
    sem_init(&baggage_area, 0, NUM_BAGGAGE_HANDLERS);
    
    // Create baggage handlers
    int handler_ids[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, &handler_ids[i]);
    }
    
    // Create baggage arrival thread
    pthread_create(&arrival_thread, NULL, baggage_arrival, NULL);
    
    // Wait for all threads to finish (this won't happen in this simulation)
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }
    
    pthread_join(arrival_thread, NULL);
    
    // Cleanup
    sem_destroy(&baggage_area);
    pthread_mutex_destroy(&luggage_mutex);
    
    return 0;
}