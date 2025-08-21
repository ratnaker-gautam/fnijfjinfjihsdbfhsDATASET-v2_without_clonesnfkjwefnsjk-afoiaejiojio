//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void initBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
    numBags = NUM_BAGS;
}

void printBags() {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Status %d\n", i, bags[i].destination, bags[i].status);
    }
}

void sortBags() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBag(int bagIndex, int destination) {
    bags[bagIndex].destination = destination;
    bags[bagIndex].status = 1;
}

void unloadBag(int bagIndex) {
    bags[bagIndex].status = 0;
}

int main() {
    srand(time(NULL));
    initBags();
    printBags();
    sortBags();
    for (int i = 0; i < numBags; i++) {
        loadBag(i, bags[i].destination);
    }
    printBags();
    for (int i = 0; i < numBags; i++) {
        unloadBag(i);
    }
    printBags();
    return 0;
}