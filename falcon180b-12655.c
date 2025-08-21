//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is going to %d and is %d units big.\n", bags[i].id, bags[i].destination, bags[i].size);
    }
}

void sortBagsBySize() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void sortBagsByDestination() {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is being sent to conveyor belt %d.\n", bags[i].id, bags[i].destination);
    }
}

int main() {
    generateBags();
    printBags();
    sortBagsBySize();
    distributeBags();

    return 0;
}