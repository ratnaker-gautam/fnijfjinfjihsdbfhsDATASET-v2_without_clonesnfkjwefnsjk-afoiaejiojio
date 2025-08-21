//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50

typedef struct {
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
}

void printBags() {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d is going to destination %d and is %d units in size.\n", i, bags[i].destination, bags[i].size);
    }
}

void sortBagsBySize() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d is being sent to destination %d.\n", i, bags[i].destination);
    }
}

int main() {
    generateBags();
    sortBagsBySize();
    distributeBags();
    return 0;
}