//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define SIMULATION_TIME 60

typedef struct {
    int id;
    int destination;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 3 + 1;
    }
}

void printBags(Bag bags[], int numBags) {
    printf("Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printf("ID: %d, Destination: %d\n", bags[i].id, bags[i].destination);
    }
}

void sortBags(Bag bags[], int numBags, int (*compare)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(Bag), compare);
}

int compareById(const void *a, const void *b) {
    return (*(Bag *)a).id - (*(Bag *)b).id;
}

int compareByDestination(const void *a, const void *b) {
    return (*(Bag *)a).destination - (*(Bag *)b).destination;
}

void simulateBaggageHandling(Bag bags[], int numBags) {
    printf("Simulating baggage handling...\n");
    fflush(stdout);

    for (int i = 0; i < SIMULATION_TIME; i++) {
        if (i % 10 == 0) {
            printf("Time remaining: %d seconds\n", SIMULATION_TIME - i);
            fflush(stdout);
        }

        int numSortedBags = 0;

        while (numSortedBags < numBags) {
            int bagId = rand() % numBags;
            Bag bag = bags[bagId];

            int j;
            for (j = 0; j < numBags - 1; j++) {
                if (bag.id > bags[j].id) {
                    bags[j] = bags[j + 1];
                }
            }

            bags[j] = bag;
            numSortedBags++;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printBags(bags, NUM_BAGS);

    simulateBaggageHandling(bags, NUM_BAGS);

    return 0;
}