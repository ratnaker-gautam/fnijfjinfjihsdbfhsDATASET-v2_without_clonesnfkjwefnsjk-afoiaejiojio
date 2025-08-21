//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 10

// Structure to represent a bag
typedef struct {
    int id;
    int arrival_time;
    int processing_time;
} Bag;

Bag baggage[NUM_BAGS];
sem_t available_handlers;

// Function to simulate baggage handling
void* handle_baggage(void* arg) {
    int handler_id = *((int*)arg);

    while (1) {
        sem_wait(&available_handlers);
        
        // Find a bag to process
        for (int i = 0; i < NUM_BAGS; i++) {
            if (baggage[i].arrival_time <= 0) {
                printf("Handler %d is processing bag %d\n", handler_id, baggage[i].id);
                sleep(baggage[i].processing_time); // Simulate processing time
                printf("Handler %d completed processing bag %d\n", handler_id, baggage[i].id);
                
                // Mark bag as processed
                baggage[i].arrival_time = -1; 
                sem_post(&available_handlers);
                break;
            }
        }
        sem_post(&available_handlers);
        if (baggage[NUM_BAGS - 1].arrival_time == -1) // If all bags are processed
            break;
    }

    return NULL;
}

// Function to create bags
void create_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage[i].id = i + 1;
        baggage[i].arrival_time = rand() % (NUM_BAGS * 2); // Random arrival times
        baggage[i].processing_time = rand() % 3 + 1; // Processing time between 1 to 3 seconds
    }
}

int main() {
    srand(time(NULL));
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    int handler_ids[NUM_BAGGAGE_HANDLERS];

    // Initialize the semaphore
    sem_init(&available_handlers, 0, NUM_BAGGAGE_HANDLERS);
    
    // Create baggage
    create_bags();

    // Create baggage handlers
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, handle_baggage, &handler_ids[i]);
    }

    // Wait for all handlers to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Final cleanup
    sem_destroy(&available_handlers);

    printf("All bags have been processed.\n");
    return 0;
}