//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WEIGHT 50

typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = 0; j < NUM_BAGS - i - 1; j++) {
            if (bags[j].destination > bags[j + 1].destination) {
                Bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight %dkg, Destination %d\n", bags[i].id, bags[i].weight, bags[i].destination);
    }
}

int main() {
    generateBags();
    sortBags();
    printBags();

    return 0;
}