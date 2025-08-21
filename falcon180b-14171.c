//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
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
int numBags = 0;

void generateBag() {
    int dest = rand() % NUM_DESTINATIONS;
    int status = rand() % 3;

    bags[numBags].destination = dest;
    bags[numBags].status = status;

    numBags++;
}

void printBag(int i) {
    printf("Bag %d is destined for location %d and is ", i, bags[i].destination);

    switch (bags[i].status) {
        case 0:
            printf("on the conveyor belt.\n");
            break;
        case 1:
            printf("in a cart.\n");
            break;
        case 2:
            printf("being loaded onto the plane.\n");
            break;
    }
}

void main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generateBag();
    }

    printf("The baggage handling system has %d bags to process.\n", numBags);

    int conveyorBeltCapacity = 5;
    int numBagsOnConveyorBelt = 0;
    int numBagsInCart = 0;
    int numBagsBeingLoaded = 0;

    while (numBagsOnConveyorBelt + numBagsInCart + numBagsBeingLoaded < numBags) {
        printf("Current status:\n");
        printf("On conveyor belt: %d bags\n", numBagsOnConveyorBelt);
        printf("In cart: %d bags\n", numBagsInCart);
        printf("Being loaded: %d bags\n", numBagsBeingLoaded);

        int bagIndex = rand() % numBags;

        if (bags[bagIndex].status == 0 && numBagsOnConveyorBelt < conveyorBeltCapacity) {
            numBagsOnConveyorBelt++;
            bags[bagIndex].status = 1;
        } else if (bags[bagIndex].status == 1 && numBagsInCart < NUM_DESTINATIONS) {
            numBagsInCart++;
            bags[bagIndex].status = 2;
        } else if (bags[bagIndex].status == 2 && numBagsBeingLoaded < NUM_DESTINATIONS) {
            numBagsBeingLoaded++;
            bags[bagIndex].status = 0;
        }

        printBag(bagIndex);
    }

    printf("All bags have been processed.\n");
}