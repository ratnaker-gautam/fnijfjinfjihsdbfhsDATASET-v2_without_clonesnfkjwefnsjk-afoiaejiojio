//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_HANDLERS 5

// Bag structure
typedef struct {
    int id;
    char name[50];
    int weight;
    int size;
} Bag;

// Handler structure
typedef struct {
    int id;
    int bags[MAX_BAGS];
    int numBags;
} Handler;

// Bag list
Bag bags[MAX_BAGS];

// Handler list
Handler handlers[MAX_HANDLERS];

void* bagHandler(void* arg) {
    Handler* handler = (Handler*)arg;
    srand(time(NULL));

    int bagID = rand() % MAX_BAGS;
    int bagWeight = rand() % 100;
    int bagSize = rand() % 10;

    printf("Handler %d grabbed bag %d (%d kg, %dx%d cm)\n", handler->id, bagID, bagWeight, bagSize, bagSize);

    bags[bagID].id = bagID;
    bags[bagID].weight = bagWeight;
    bags[bagID].size = bagSize;
    handler->bags[handler->numBags++] = bagID;

    return NULL;
}

int main() {
    srand(time(NULL));

    // Initialize bag and handler lists
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 100;
        bags[i].size = rand() % 10;
    }

    for (int i = 0; i < MAX_HANDLERS; i++) {
        handlers[i].id = i;
        handlers[i].numBags = 0;
    }

    // Create handler threads
    pthread_t threads[MAX_HANDLERS];
    for (int i = 0; i < MAX_HANDLERS; i++) {
        pthread_create(&threads[i], NULL, bagHandler, (void*)&handlers[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_HANDLERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print bag and handler lists
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d (%d kg, %dx%d cm)\n", bags[i].id, bags[i].weight, bags[i].size, bags[i].size);
    }

    for (int i = 0; i < MAX_HANDLERS; i++) {
        printf("Handler %d grabbed %d bags\n", handlers[i].id, handlers[i].numBags);
    }

    return 0;
}