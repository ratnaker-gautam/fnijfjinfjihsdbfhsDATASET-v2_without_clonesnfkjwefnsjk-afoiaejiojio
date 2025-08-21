//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define MAX_BAGS 10
#define NUM_PLANES 3

typedef struct {
    int bag_id;
    char destination[50];
} Bag;

Bag baggage[MAX_BAGS];
int bag_count = 0;
sem_t empty, full;
pthread_mutex_t mutex;

void* check_in_bag(void* arg) {
    int plane_id = *(int*)arg;
    char destinations[NUM_PLANES][50] = { "New York", "London", "Tokyo" };
    
    for (int i = 0; i < 5; i++) {
        sem_wait(&empty);
        pthread_mutex_lock(&mutex);
        
        // Simulate bag creation
        baggage[bag_count].bag_id = bag_count + 1;
        strcpy(baggage[bag_count].destination, destinations[plane_id]);
        printf("Checked in Bag ID: %d to %s\n", baggage[bag_count].bag_id, baggage[bag_count].destination);
        bag_count++;
        
        pthread_mutex_unlock(&mutex);
        sem_post(&full);
        
        sleep(rand() % 3);  // Simulate time taken to check in a bag
    }
    return NULL;
}

void* process_bags(void* arg) {
    while (1) {
        sem_wait(&full);
        pthread_mutex_lock(&mutex);
        
        if (bag_count == 0) {
            pthread_mutex_unlock(&mutex);
            sem_post(&full);
            return NULL;  // Exit if no bags are left
        }
        
        Bag processed_bag = baggage[--bag_count];
        printf("Processing Bag ID: %d for destination %s\n", processed_bag.bag_id, processed_bag.destination);
        
        pthread_mutex_unlock(&mutex);
        sem_post(&empty);
        
        sleep(2);  // Simulate time taken to process a bag
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    
    sem_init(&empty, 0, MAX_BAGS);
    sem_init(&full, 0, 0);
    pthread_mutex_init(&mutex, NULL);
    
    pthread_t check_in_threads[NUM_PLANES];
    int plane_ids[NUM_PLANES] = { 0, 1, 2 };
    
    // Create threads for each plane
    for (int i = 0; i < NUM_PLANES; i++) {
        pthread_create(&check_in_threads[i], NULL, check_in_bag, (void*)&plane_ids[i]);
    }
    
    pthread_t processing_thread;
    pthread_create(&processing_thread, NULL, process_bags, NULL);
    
    // Wait for the check-in threads to finish
    for (int i = 0; i < NUM_PLANES; i++) {
        pthread_join(check_in_threads[i], NULL);
    }

    // Signal termination to processing thread
    sem_post(&full);
    pthread_join(processing_thread, NULL);
    
    // Cleanup
    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&mutex);
    
    printf("Baggage handling simulation completed.\n");
    return 0;
}