//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_BAGGAGE_HANDLERS 4
#define NUM_BAGGAGE_ITEMS 100
#define MAX_BAGGAGE_WEIGHT 50
#define MAX_DELAY_TIME 5

// Baggage item struct
typedef struct baggage_item {
    int id;
    int weight;
    bool is_fragile;
} baggage_item;

// Baggage handler thread struct
typedef struct baggage_handler_thread_args {
    int id;
    baggage_item *baggage_items;
    int num_baggage_items;
} baggage_handler_thread_args;

// Global variables
baggage_item baggage_items[NUM_BAGGAGE_ITEMS];
pthread_mutex_t baggage_items_mutex = PTHREAD_MUTEX_INITIALIZER;
int num_baggage_items_processed = 0;
bool is_simulation_running = true;

// Function to generate a random baggage item
baggage_item generate_random_baggage_item() {
    baggage_item item;
    item.id = rand() % NUM_BAGGAGE_ITEMS;
    item.weight = rand() % MAX_BAGGAGE_WEIGHT + 1;
    item.is_fragile = rand() % 2 == 0;
    return item;
}

// Function to simulate a baggage handler processing a baggage item
void baggage_handler_process_item(baggage_handler_thread_args *args, baggage_item *item) {
    // Acquire the lock on the baggage items array
    pthread_mutex_lock(&baggage_items_mutex);

    // Check if the baggage item has already been processed
    if (item->id == -1) {
        // Item has already been processed, release the lock and return
        pthread_mutex_unlock(&baggage_items_mutex);
        return;
    }

    // Process the baggage item
    printf("Baggage handler %d processing baggage item %d (weight: %d, fragile: %s)\n",
        args->id, item->id, item->weight, item->is_fragile ? "true" : "false");

    // Simulate a delay in processing the baggage item
    sleep(rand() % MAX_DELAY_TIME + 1);

    // Mark the baggage item as processed
    item->id = -1;

    // Release the lock on the baggage items array
    pthread_mutex_unlock(&baggage_items_mutex);

    // Increment the number of baggage items processed
    num_baggage_items_processed++;
}

// Function to simulate a baggage handler thread
void *baggage_handler_thread(void *args) {
    baggage_handler_thread_args *thread_args = (baggage_handler_thread_args *)args;

    // Continuously process baggage items until the simulation is stopped
    while (is_simulation_running) {
        // Acquire the lock on the baggage items array
        pthread_mutex_lock(&baggage_items_mutex);

        // Find an unprocessed baggage item
        baggage_item *item = NULL;
        for (int i = 0; i < thread_args->num_baggage_items; i++) {
            if (thread_args->baggage_items[i].id != -1) {
                item = &thread_args->baggage_items[i];
                break;
            }
        }

        // Release the lock on the baggage items array
        pthread_mutex_unlock(&baggage_items_mutex);

        // If an unprocessed baggage item was found, process it
        if (item != NULL) {
            baggage_handler_process_item(thread_args, item);
        }
    }

    return NULL;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the baggage items
    for (int i = 0; i < NUM_BAGGAGE_ITEMS; i++) {
        baggage_items[i] = generate_random_baggage_item();
    }

    // Create the baggage handler threads
    pthread_t baggage_handler_threads[NUM_BAGGAGE_HANDLERS];
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        baggage_handler_thread_args *args = malloc(sizeof(baggage_handler_thread_args));
        args->id = i;
        args->baggage_items = baggage_items;
        args->num_baggage_items = NUM_BAGGAGE_ITEMS;
        pthread_create(&baggage_handler_threads[i], NULL, baggage_handler_thread, (void *)args);
    }

    // Wait for the baggage handler threads to finish
    for (int i = 0; i < NUM_BAGGAGE_HANDLERS; i++) {
        pthread_join(baggage_handler_threads[i], NULL);
    }

    // Print the number of baggage items processed
    printf("Total number of baggage items processed: %d\n", num_baggage_items_processed);

    return 0;
}