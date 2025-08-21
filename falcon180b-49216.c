//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50
#define BAG_WEIGHT_LIMIT 20

typedef struct {
    int destination;
    int weight;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % (BAG_WEIGHT_LIMIT + 1);
        bags[i].size = rand() % (BAG_SIZE + 1);
    }
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d, Size %d\n", i + 1, bags[i].destination, bags[i].weight, bags[i].size);
    }
}

int main() {
    generateBags();
    sortBags();
    printBags();

    return 0;
}