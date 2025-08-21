//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DEST 10
#define MAX_BAG_SIZE 50

typedef struct {
    int destination;
    int size;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;
int numDestinations = NUM_DESTINATIONS;
int numBagsPerDest[NUM_DESTINATIONS] = {0};
int maxDestIndex = 0;
int maxBagsPerDest = 0;
int numProcessedBags = 0;
int numDroppedBags = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % numDestinations;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].status = 0;
    }
    numDestinations = NUM_DESTINATIONS;
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        numBagsPerDest[i] = 0;
    }
    maxDestIndex = 0;
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        if (numBagsPerDest[i] > maxBagsPerDest) {
            maxDestIndex = i;
            maxBagsPerDest = numBagsPerDest[i];
        }
    }
}

void processBag(int bagIndex) {
    Bag* bag = &bags[bagIndex];
    if (bag->status == 0) {
        bag->status = 1;
        numProcessedBags++;
    } else if (bag->status == 1) {
        bag->status = 2;
        numDroppedBags++;
    }
}

void printStats() {
    printf("Total bags processed: %d\n", numProcessedBags);
    printf("Total bags dropped: %d\n", numDroppedBags);
    printf("Max bags per destination: %d\n", maxBagsPerDest);
    printf("Destination with max bags: %d\n", maxDestIndex);
}

int main() {
    init();
    int bagIndex;
    for (int i = 0; i < NUM_BAGS; i++) {
        bagIndex = rand() % NUM_BAGS;
        processBag(bagIndex);
    }
    printStats();
    return 0;
}