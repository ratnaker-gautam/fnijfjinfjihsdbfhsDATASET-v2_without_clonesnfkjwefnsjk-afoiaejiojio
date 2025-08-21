//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_SIZE 50

typedef struct {
    int id;
    int size;
    int destination;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].destination = rand() % 3 + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d, Size: %d, Destination: %d\n", bag.id, bag.size, bag.destination);
}

int main() {
    generateBags();

    int numBagsOnConveyor = 0;
    int numBagsSorted = 0;

    while (numBagsOnConveyor < NUM_BAGS) {
        Bag bag = bags[numBagsOnConveyor];
        printf("Bag %d loaded onto conveyor belt.\n", bag.id);
        numBagsOnConveyor++;

        while (numBagsSorted < numBagsOnConveyor && bags[numBagsSorted - 1].destination <= bag.destination) {
            numBagsSorted++;
        }

        for (int i = numBagsSorted - 1; i >= numBagsOnConveyor - 1; i--) {
            bags[i + 1] = bags[i];
        }

        bags[numBagsSorted] = bag;
        printf("Bag %d sorted to destination %d.\n", bag.id, bag.destination);
        numBagsSorted++;
    }

    return 0;
}