//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_BAGGAGE_HANDLERS 3
#define NUM_BAGS 20

// Structure to represent a baggage item
typedef struct {
    int id;
    int processing_time; // Time taken to process the bag
} Bag;

// Global variables
Bag bags[NUM_BAGS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Statistics
int bags_processed = 0;
float total_wait_time = 0.0;

// Function to generate a random processing time between 1 to 5 seconds
int generate_processing_time() {
    return rand() % 5 + 1;
}

// Baggage handler thread function
void* baggage_handler(void* arg) {
    while (1) {
        pthread_mutex_lock(&mutex);
        
        if (bags_processed >= NUM_BAGS) {
            pthread_mutex_unlock(&mutex);
            break; // Exit if all bags are processed
        }

        // Simulate picking up a bag for processing
        Bag current_bag = bags[bags_processed];
        bags_processed++;
        
        pthread_mutex_unlock(&mutex);

        // Simulate the time taken to process the bag
        printf("Handler %ld is processing bag #%d for %d seconds.\n", (long)arg, current_bag.id, current_bag.processing_time);
        sleep(current_bag.processing_time);
        
        // Update statistics
        total_wait_time += current_bag.processing_time;
        printf("Handler %ld finished processing bag #%d.\n", (long)arg, current_bag.id);
    }

    return NULL;
}

// Main function
int main() {
    srand(time(NULL));

    // Initialize bags with random processing times
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].processing_time = generate_processing_time();
    }

    // Create baggage handlers
    pthread_t handlers[NUM_BAGGAGE_HANDLERS];
    for (long i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, baggage_handler, (void*)i);
    }

    // Wait for all baggage handlers to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    // Calculate and display statistics
    float average_wait_time = total_wait_time / NUM_BAGS;
    printf("\nStatistics:\n");
    printf("Total bags processed: %d\n", NUM_BAGS);
    printf("Total processing time: %.2f seconds\n", total_wait_time);
    printf("Average processing time per bag: %.2f seconds\n", average_wait_time);
    
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}