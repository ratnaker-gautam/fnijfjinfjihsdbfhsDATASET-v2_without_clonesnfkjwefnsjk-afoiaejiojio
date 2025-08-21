//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_DESTINATIONS 50
#define MAX_BAG_SIZE 50
#define MAX_CONVEYOR_SPEED 5

typedef struct {
    int id;
    int destination;
    int size;
} Bag;

void initializeBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % MAX_DESTINATIONS + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Size %d\n", bags[i].id, bags[i].destination, bags[i].size);
    }
}

void sortBagsByDestination(Bag bags[], int numBags) {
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

void distributeBags(Bag bags[], int numBags, int numConveyors) {
    int bagsPerConveyor = numBags / numConveyors;
    int remainder = numBags % numConveyors;

    for (int i = 0; i < numConveyors; i++) {
        int startIndex = i * bagsPerConveyor;
        int endIndex = (i == numConveyors - 1)? numBags - 1 : (i + 1) * bagsPerConveyor - 1;

        for (int j = startIndex; j <= endIndex; j++) {
            printf("Bag %d sent to Conveyor %d\n", bags[j].id, i + 1);
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    int numBags = rand() % MAX_BAGS + 1;

    initializeBags(bags, numBags);
    printBags(bags, numBags);
    sortBagsByDestination(bags, numBags);
    distributeBags(bags, numBags, 5);

    return 0;
}