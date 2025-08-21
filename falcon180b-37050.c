//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_RETRIES 3

typedef struct {
    int id;
    int destination;
    int retries;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 3 + 1;
        bags[i].retries = 0;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for location %d and has %d retries remaining.\n", bag.id, bag.destination, bag.retries);
}

void moveBags() {
    int numMoved = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].retries >= MAX_RETRIES) {
            printf("Bag %d has exceeded the maximum number of retries and will be discarded.\n", bags[i].id);
            continue;
        }
        int currentLocation = bags[i].destination;
        int newLocation = rand() % 3 + 1;
        while (newLocation == currentLocation) {
            newLocation = rand() % 3 + 1;
        }
        bags[i].destination = newLocation;
        printf("Bag %d has been moved from location %d to location %d.\n", bags[i].id, currentLocation, newLocation);
        numMoved++;
    }
    if (numMoved == 0) {
        printf("No bags were moved this round.\n");
    }
}

int main() {
    generateBags();
    int round = 1;
    while (1) {
        moveBags();
        printf("\nRound %d complete.\n\n", round);
        round++;
    }
    return 0;
}