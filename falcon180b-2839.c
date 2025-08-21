//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int conveyorBelt[NUM_BAGS];
int numBagsOnConveyor = 0;
int numBagsOffConveyor = 0;
int numBagsAtDestination = 0;

void initBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void putBagOnConveyor(int bagId) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bagId) {
            conveyorBelt[numBagsOnConveyor++] = i;
            break;
        }
    }
}

void moveConveyor() {
    for (int i = 0; i < numBagsOnConveyor; i++) {
        int bagId = conveyorBelt[i];
        bags[bagId].destination = rand() % NUM_DESTINATIONS + 1;
        putBagOnConveyor(bagId);
    }
    numBagsOnConveyor = 0;
}

void sortBag(int bagId) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bagId) {
            bags[i].destination = rand() % NUM_DESTINATIONS + 1;
            putBagOnConveyor(bagId);
            break;
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    srand(time(NULL));
    initBags();
    for (int i = 0; i < NUM_BAGS; i++) {
        putBagOnConveyor(i);
    }
    while (numBagsOnConveyor > 0 || numBagsOffConveyor > 0) {
        moveConveyor();
    }
    printBags();
    return 0;
}