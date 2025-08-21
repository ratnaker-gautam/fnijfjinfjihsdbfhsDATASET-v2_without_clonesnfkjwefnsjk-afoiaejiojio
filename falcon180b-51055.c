//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10
#define MAX_BAGS_PER_CONVEYOR 20

typedef struct {
    int destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

int conveyor[MAX_BAGS_PER_CONVEYOR];
int numConveyor = 0;

int destination[NUM_DESTINATIONS];
int numDestinations = 0;

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % 100;
        numBags++;
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destination[i] = i;
        numDestinations++;
    }

    int numConveyors = 0;
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        if (numConveyors == MAX_BAGS_PER_CONVEYOR) {
            numConveyors = 0;
        }
        conveyor[numConveyors] = i;
        numConveyors++;
    }

    int numBagsProcessed = 0;
    int numBagsDropped = 0;

    while (numBagsProcessed < numBags) {
        int conveyorIndex = rand() % MAX_BAGS_PER_CONVEYOR;
        int conveyorDest = conveyor[conveyorIndex];

        int bagIndex = rand() % numBags;
        Bag bag = bags[bagIndex];

        if (bag.destination == conveyorDest) {
            numBagsProcessed++;
        } else {
            numBagsDropped++;
        }
    }

    printf("Total bags processed: %d\n", numBagsProcessed);
    printf("Total bags dropped: %d\n", numBagsDropped);

    return 0;
}