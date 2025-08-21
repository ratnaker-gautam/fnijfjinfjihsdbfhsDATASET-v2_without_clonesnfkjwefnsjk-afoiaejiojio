//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
} Bag;

void generateBags(Bag* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % NUM_DESTINATIONS);
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for %c\n", bag.id, bag.destination);
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generateBags(bags);

    int numBagsOnConveyor = 0;
    int numBagsSorted = 0;

    while (numBagsOnConveyor < NUM_BAGS) {
        printf("Bag %d has been placed on the conveyor belt.\n", bags[numBagsOnConveyor].id);
        numBagsOnConveyor++;
    }

    while (numBagsSorted < NUM_BAGS) {
        int bagId = rand() % NUM_BAGS;
        if (bags[bagId].destination == 'A') {
            printf("Bag %d has been sorted to destination A.\n", bags[bagId].id);
            numBagsSorted++;
        } else if (bags[bagId].destination == 'B') {
            printf("Bag %d has been sorted to destination B.\n", bags[bagId].id);
            numBagsSorted++;
        } else if (bags[bagId].destination == 'C') {
            printf("Bag %d has been sorted to destination C.\n", bags[bagId].id);
            numBagsSorted++;
        }
    }

    return 0;
}