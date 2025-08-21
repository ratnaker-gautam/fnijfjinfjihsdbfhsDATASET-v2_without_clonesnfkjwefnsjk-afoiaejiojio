//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50

typedef struct {
    int id;
    int weight;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % BAG_SIZE + 1;
    }
}

void printBag(int bagId) {
    printf("Bag %d weighs %d kg.\n", bagId, bags[bagId - 1].weight);
}

void sortBags(int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    generateBags();
    printf("Unsorted bags:\n");
    for (int i = 1; i <= NUM_BAGS; i++) {
        printBag(i);
    }
    sortBags(NUM_BAGS);
    printf("\nSorted bags:\n");
    for (int i = 1; i <= NUM_BAGS; i++) {
        printBag(i);
    }
    return 0;
}