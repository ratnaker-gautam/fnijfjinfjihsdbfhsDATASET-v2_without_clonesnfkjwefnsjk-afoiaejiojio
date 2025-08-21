//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_DESTINATIONS 10
#define BAG_SIZE 100

typedef struct {
    int id;
    int destination;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE;
    }
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination && bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d\n", bags[i].id, bags[i].destination, bags[i].weight);
    }
}

int main() {
    generateBags();
    sortBags();
    printBags();

    return 0;
}