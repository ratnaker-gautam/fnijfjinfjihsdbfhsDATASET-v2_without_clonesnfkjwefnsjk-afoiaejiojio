//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define BAG_SIZE 3

typedef struct {
    int destination;
    int index;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].index = i;
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d\n", i, bags[i].destination);
    }
}

void sortBagsByDestination(int destination) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination) {
            bags[i].index = i;
        } else {
            bags[i].index = -1;
        }
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].index!= -1) {
            Bag temp = bags[i];
            bags[i] = bags[bags[i].index];
            bags[temp.index] = temp;
        }
    }
}

void printSortedBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].index!= -1) {
            printf("Bag %d: Destination %d\n", i, bags[i].destination);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBags();
    printBags();
    int destination;
    printf("Enter a destination: ");
    scanf("%d", &destination);
    sortBagsByDestination(destination);
    printSortedBags();
    return 0;
}