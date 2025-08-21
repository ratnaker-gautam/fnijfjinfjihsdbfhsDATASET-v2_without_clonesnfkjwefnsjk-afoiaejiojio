//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WEIGHT 50
#define MAX_SIZE 100

typedef struct {
    int weight;
    int size;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT + 1;
        bags[i].size = rand() % MAX_SIZE + 1;
    }
}

void printBag(Bag bag) {
    printf("Weight: %dkg, Size: %dL\n", bag.weight, bag.size);
}

int main() {
    Bag bags[NUM_BAGS];

    generateBags(bags);

    int maxWeight = 0;
    int maxSize = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].weight > maxWeight) {
            maxWeight = bags[i].weight;
        }
        if (bags[i].size > maxSize) {
            maxSize = bags[i].size;
        }
    }

    printf("Largest bag by weight: ");
    printBag(bags[0]); // Assuming first bag is the largest by weight

    printf("\nLargest bag by size: ");
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].size == maxSize) {
            printBag(bags[i]);
            break;
        }
    }

    return 0;
}