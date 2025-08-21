//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_WORKERS 3

typedef struct {
    int bag_id;
    int is_loaded;
} Bag;

Bag baggage[MAX_BAGS];
sem_t empty_bags, filled_bags;

void* bag_producer(void* arg) {
    for (int i = 0; i < MAX_BAGS; ++i) {
        sem_wait(&empty_bags);
        
        // Create and load a bag
        baggage[i].bag_id = i + 1;
        baggage[i].is_loaded = 1; 
        
        printf("Producer: Bag %d created and loaded.\n", baggage[i].bag_id);
        
        sem_post(&filled_bags);
        sleep(rand() % 3);
    }
    
    return NULL;
}

void* bag_consumer(void* arg) {
    while (1) {
        sem_wait(&filled_bags);
        
        // Unload a bag
        for (int i = 0; i < MAX_BAGS; ++i) {
            if (baggage[i].is_loaded) {
                printf("Consumer: Bag %d is being unloaded.\n", baggage[i].bag_id);
                baggage[i].is_loaded = 0;
                break;
            }
        }
        
        sem_post(&empty_bags);
        sleep(rand() % 3);
    }
    
    return NULL;
}

void* bag_monitor(void* arg) {
    while (1) {
        int loaded_bags = 0;
        for (int i = 0; i < MAX_BAGS; ++i) {
            if (baggage[i].is_loaded) {
                loaded_bags++;
            }
        }
        printf("Monitor: Currently loaded bags: %d\n", loaded_bags);
        sleep(5);
    }
    
    return NULL;
}

int main() {
    pthread_t producers[NUM_WORKERS], consumers[NUM_WORKERS], monitor;

    sem_init(&empty_bags, 0, MAX_BAGS);
    sem_init(&filled_bags, 0, 0);

    // Start producer threads
    for (int i = 0; i < NUM_WORKERS; ++i) {
        if (pthread_create(&producers[i], NULL, bag_producer, NULL) != 0) {
            perror("Failed to create producer thread");
            return EXIT_FAILURE;
        }
    }

    // Start consumer threads
    for (int i = 0; i < NUM_WORKERS; ++i) {
        if (pthread_create(&consumers[i], NULL, bag_consumer, NULL) != 0) {
            perror("Failed to create consumer thread");
            return EXIT_FAILURE;
        }
    }

    // Start a monitor thread
    if (pthread_create(&monitor, NULL, bag_monitor, NULL) != 0) {
        perror("Failed to create monitor thread");
        return EXIT_FAILURE;
    }

    // Wait for producer threads to finish
    for (int i = 0; i < NUM_WORKERS; ++i) {
        pthread_join(producers[i], NULL);
    }

    // Assuming the consumer threads run indefinitely, we will not join them
    // To properly handle them, consider providing a mechanism to terminate them gracefully.

    sem_destroy(&empty_bags);
    sem_destroy(&filled_bags);

    return EXIT_SUCCESS;
}