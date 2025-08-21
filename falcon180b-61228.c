//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50
#define MIN_BAG_WEIGHT 20
#define MAX_BAG_WEIGHT 100

typedef struct {
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % (MAX_BAG_WEIGHT - MIN_BAG_WEIGHT) + MIN_BAG_WEIGHT;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        numBags++;
    }
}

void printBags() {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: weight = %d, destination = %d\n", i, bags[i].weight, bags[i].destination);
    }
}

void sortBags() {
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

void handleBag(int bagIndex) {
    int destination = bags[bagIndex].destination;
    printf("Bag %d is being sent to destination %d\n", bagIndex, destination);
}

int main() {
    srand(time(0));
    generateBags();
    printBags();
    sortBags();
    for (int i = 0; i < numBags; i++) {
        handleBag(i);
    }
    return 0;
}