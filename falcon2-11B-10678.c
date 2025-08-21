//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_BAG_WEIGHT 50

typedef struct {
    int bagId;
    int destination;
    int weight;
} Bag;

int main() {
    srand(time(NULL)); // Seed random number generator

    Bag bags[MAX_BAGS];
    int numBags = 0;

    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].bagId = i + 1;
        bags[i].destination = rand() % 3 + 1;
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        numBags++;
    }

    int currentBag = 0;
    int numArrivedBags = 0;

    while (numBags > 0) {
        int numBagsArrived = 0;

        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].destination == currentBag && bags[i].weight > 0) {
                bags[i].weight--;
                numBags--;
                numBagsArrived++;
                printf("Bag %d arrived at destination %d, weight %d\n", bags[i].bagId, currentBag, bags[i].weight);
            } else if (bags[i].destination!= currentBag) {
                currentBag = bags[i].destination;
            }
        }

        if (numBagsArrived == 0) {
            printf("No bags arrived at destination %d\n", currentBag);
        } else {
            printf("Number of bags arrived at destination %d: %d\n", currentBag, numBagsArrived);
        }
    }

    return 0;
}