//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50

typedef struct {
    int destination;
    int weight;
} Baggage;

Baggage bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        int destination = rand() % NUM_DESTINATIONS;
        int weight = rand() % BAG_SIZE + 1;
        bags[i].destination = destination;
        bags[i].weight = weight;
    }
}

void sortBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination && bags[i].weight > bags[j].weight) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int index = bags[i].destination - 1;
        destinations[index] += bags[i].weight;
    }
}

void printDestinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Destination %d: %d kg\n", i + 1, destinations[i]);
    }
}

int main() {
    generateBags();
    sortBags();
    distributeBags();
    printDestinations();

    return 0;
}