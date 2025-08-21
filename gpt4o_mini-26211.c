//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_BAGS 10
#define BELT_COUNT 3
#define MAX_TIME 5

typedef struct {
    int id;
    char status[20];
} Bag;

Bag bags[MAX_BAGS];
pthread_mutex_t lock;

void* handleBag(void* arg) {
    Bag* bag = (Bag*)arg;

    // Simulate baggage handling process
    for (int belt = 0; belt < BELT_COUNT; belt++) {
        // Simulating different processes
        sprintf(bag->status, "On Belt %d", belt + 1);
        printf("Bag %d: %s...\n", bag->id, bag->status);
        
        // Sleep for a random time between 1 and MAX_TIME seconds
        sleep(rand() % MAX_TIME + 1);
    }
    
    // Bag's final status
    sprintf(bag->status, "Handled");
    printf("Bag %d: %s\n", bag->id, bag->status);
    
    return NULL;
}

void initializeBags() {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        strcpy(bags[i].status, "Waiting");
    }
}

int main() {
    srand((unsigned)time(NULL));
    pthread_t threads[MAX_BAGS];
    pthread_mutex_init(&lock, NULL);
    
    // Initialize bags
    initializeBags();

    printf("Welcome to the Airport Baggage Handling System!\n");
    printf("Processing %d bags...\n", MAX_BAGS);

    // Create threads for each bag handling
    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_create(&threads[i], NULL, handleBag, (void*)&bags[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_BAGS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All bags have been processed. Safe travels!\n");

    // Clean-up
    pthread_mutex_destroy(&lock);
    return 0;
}