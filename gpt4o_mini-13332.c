//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_BAGGAGE_CARRIERS 3
#define NUM_BAGS 20

typedef struct {
    int bag_id;
    int status; // 0 for waiting, 1 for loaded, 2 for delivered
} Bag;

Bag baggage[NUM_BAGS];
sem_t semaphore;
pthread_mutex_t mutex;

void* baggage_handler(void* arg) {
    int carrier_id = *((int*)arg);
    int loaded_bags = 0;

    while (loaded_bags < NUM_BAGS) {
        sem_wait(&semaphore);
        pthread_mutex_lock(&mutex);
        
        for (int i = 0; i < NUM_BAGS; i++) {
            if (baggage[i].status == 0) {
                baggage[i].status = 1; // load the bag
                printf("Carrier %d is loading bag %d\n", carrier_id, baggage[i].bag_id);
                loaded_bags++;
                break;
            }
        }
        
        pthread_mutex_unlock(&mutex);
        sem_post(&semaphore);
        
        // Simulate loading time
        usleep(rand() % 1000000); // Simulates a delay based on loading time
    }
    
    pthread_exit(NULL);
}

void* baggage_deliverer(void* arg) {
    int delivered_bags = 0;

    while (delivered_bags < NUM_BAGS) {
        sem_wait(&semaphore);
        pthread_mutex_lock(&mutex);
        
        for (int i = 0; i < NUM_BAGS; i++) {
            if (baggage[i].status == 1) {
                baggage[i].status = 2; // deliver the bag
                printf("Delivering bag %d\n", baggage[i].bag_id);
                delivered_bags++;
                break;
            }
        }
        
        pthread_mutex_unlock(&mutex);
        sem_post(&semaphore);
        
        // Simulate delivery time
        usleep(rand() % 1000000); // Simulates a delay based on delivery time
    }

    pthread_exit(NULL);
}

int main() {
    srand(time(NULL));
    
    // Initialize baggage
    for (int i = 0; i < NUM_BAGS; i++) {
        baggage[i].bag_id = i + 1;
        baggage[i].status = 0; // all bags are initially waiting
    }

    pthread_t carriers[NUM_BAGGAGE_CARRIERS];
    pthread_t deliverer;

    sem_init(&semaphore, 0, NUM_BAGS);
    pthread_mutex_init(&mutex, NULL);

    // Create baggage handlers
    int carrier_ids[NUM_BAGGAGE_CARRIERS];
    for (int i = 0; i < NUM_BAGGAGE_CARRIERS; i++) {
        carrier_ids[i] = i + 1;
        pthread_create(&carriers[i], NULL, baggage_handler, (void*)&carrier_ids[i]);
    }

    // Create baggage deliverer
    pthread_create(&deliverer, NULL, baggage_deliverer, NULL);

    // Wait for all threads to finish
    for (int i = 0; i < NUM_BAGGAGE_CARRIERS; i++) {
        pthread_join(carriers[i], NULL);
    }
    pthread_join(deliverer, NULL);

    // Cleanup and exit
    sem_destroy(&semaphore);
    pthread_mutex_destroy(&mutex);

    printf("All baggage has been handled and delivered!\n");
    return 0;
}