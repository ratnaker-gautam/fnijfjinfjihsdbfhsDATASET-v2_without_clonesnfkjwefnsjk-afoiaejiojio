//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_THREADS 10

typedef struct {
    int id;
    int weight;
    int processed;
} Bag;

Bag baggage[MAX_BAGS];

sem_t available_bags;
pthread_mutex_t mutex;

void *baggage_handler(void *arg) {
    int id = *((int *)arg);
    while (1) {
        sem_wait(&available_bags); // Wait for a bag to process

        pthread_mutex_lock(&mutex);
        // Find a bag that needs to be processed
        for (int i = 0; i < MAX_BAGS; i++) {
            if (baggage[i].processed == 0) {
                printf("Handler %d is processing Bag %d (Weight: %d)\n", id, baggage[i].id, baggage[i].weight);
                baggage[i].processed = 1; // Mark the bag as processed
                break;
            }
        }
        pthread_mutex_unlock(&mutex);
        
        sleep(rand() % 3 + 1); // Simulate time taken to process the bag
    }
    return NULL;
}

void *bag_generator(void *arg) {
    int id = *((int *)arg);
    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_mutex_lock(&mutex);
        baggage[i].id = i + 1;
        baggage[i].weight = rand() % 30 + 1; // Random weight between 1 to 30
        baggage[i].processed = 0; // Mark as unprocessed
        printf("Bag %d generated with weight %d kg\n", baggage[i].id, baggage[i].weight);
        pthread_mutex_unlock(&mutex);
        
        sem_post(&available_bags); // Signal that a new bag is available
        sleep(rand() % 2 + 1); // Simulate time interval between bag generation
    }
    return NULL;
}

int main() {
    pthread_t handlers[MAX_THREADS], generator;
    sem_init(&available_bags, 0, 0); // Initialize the semaphore to 0
    pthread_mutex_init(&mutex, NULL);
    
    srand(time(NULL)); // Seed for random number generation

    // Create baggage handler threads
    int handler_ids[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        handler_ids[i] = i + 1;
        pthread_create(&handlers[i], NULL, baggage_handler, (void *)&handler_ids[i]);
    }

    // Create a single bag generator thread
    int generator_id = 1;
    pthread_create(&generator, NULL, bag_generator, (void *)&generator_id);

    // Wait for generator to finish
    pthread_join(generator, NULL);
    
    // Give some time for handlers to process remaining bags
    sleep(5);

    // Clean up
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_cancel(handlers[i]); // Stop handlers as the generator is done
        pthread_join(handlers[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    sem_destroy(&available_bags);

    printf("All bags processed and handlers terminated.\n");
    return 0;
}