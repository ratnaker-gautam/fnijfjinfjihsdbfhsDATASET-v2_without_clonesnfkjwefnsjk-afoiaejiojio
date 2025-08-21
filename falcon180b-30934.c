//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void printBag(int bagIndex) {
    printf("Bag %d: Destination %d, Status %d\n", bagIndex, bags[bagIndex].destination, bags[bagIndex].status);
}

void updateBagStatus(int bagIndex) {
    switch (bags[bagIndex].status) {
        case 0:
            bags[bagIndex].status = 1;
            printf("Bag %d has been loaded onto the plane.\n", bagIndex);
            break;
        case 1:
            bags[bagIndex].status = 2;
            printf("Bag %d has arrived at its destination.\n", bagIndex);
            break;
        default:
            printf("Invalid bag status: %d\n", bags[bagIndex].status);
            break;
    }
}

int main() {
    srand(time(NULL));
    initializeBags();

    int numBagsHandled = 0;

    while (numBagsHandled < NUM_BAGS) {
        int bagIndex = rand() % NUM_BAGS;
        if (bags[bagIndex].status == 0) {
            updateBagStatus(bagIndex);
            numBagsHandled++;
        }
    }

    return 0;
}