//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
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
int numBags = 0;

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        numBags++;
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

void printBags() {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    generateBags();
    sortBags();
    printBags();

    return 0;
}