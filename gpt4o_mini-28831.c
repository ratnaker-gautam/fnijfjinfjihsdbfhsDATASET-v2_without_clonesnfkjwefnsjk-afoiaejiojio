//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_BAGS 10
#define CONVEYOR_BELT_CAPACITY 5

typedef struct {
    int id;
    char description[50];
} Bag;

Bag conveyorBelt[CONVEYOR_BELT_CAPACITY];
int beltCount = 0;
pthread_mutex_t beltMutex;
pthread_cond_t beltCond;

void* baggageHandler(void* arg) {
    while (1) {
        pthread_mutex_lock(&beltMutex);

        while (beltCount == 0) {
            pthread_cond_wait(&beltCond, &beltMutex);
        }

        // Process the first bag on the conveyor belt
        Bag bag = conveyorBelt[0];
        for (int i = 0; i < beltCount - 1; i++) {
            conveyorBelt[i] = conveyorBelt[i + 1];
        }
        beltCount--;

        printf("Bag [ID: %d, Description: %s] picked up!\n", bag.id, bag.description);
        
        pthread_mutex_unlock(&beltMutex);
        sleep(1); // Simulate processing time
    }
    return NULL;
}

void addBag(int id, const char* description) {
    pthread_mutex_lock(&beltMutex);
    
    if (beltCount < CONVEYOR_BELT_CAPACITY) {
        Bag newBag;
        newBag.id = id;
        strncpy(newBag.description, description, sizeof(newBag.description));

        conveyorBelt[beltCount] = newBag;
        beltCount++;
        printf("Bag [ID: %d, Description: %s] added to the conveyor belt.\n", id, description);
        
        pthread_cond_signal(&beltCond);
    } else {
        printf("Conveyor belt is full! Bag [ID: %d, Description: %s] cannot be added.\n", id, description);
    }
    
    pthread_mutex_unlock(&beltMutex);
}

int main() {
    pthread_t handlerThread;
    pthread_mutex_init(&beltMutex, NULL);
    pthread_cond_init(&beltCond, NULL);

    // Create baggage handler thread
    pthread_create(&handlerThread, NULL, baggageHandler, NULL);

    // Simulate adding bags
    for (int i = 1; i <= MAX_BAGS; i++) {
        char description[50];
        snprintf(description, sizeof(description), "Bag number %d", i);
        addBag(i, description);
        sleep(1); // Simulate arrival time of bags
    }

    // Wait for the handler thread to finish (not in this simple demo)
    // In a full application, we might signal this thread to quit gracefully
    pthread_join(handlerThread, NULL);

    // Cleanup resources
    pthread_mutex_destroy(&beltMutex);
    pthread_cond_destroy(&beltCond);

    return 0;
}