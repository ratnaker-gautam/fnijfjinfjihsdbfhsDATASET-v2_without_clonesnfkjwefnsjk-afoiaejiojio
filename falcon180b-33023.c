//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 10
#define MAX_RETRIES 3

typedef struct {
    int destination;
    int retries;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].retries = 0;
    }
}

void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS);

    int numBagsAtDestinations[NUM_DESTINATIONS] = {0};

    for (int i = 0; i < NUM_BAGS; i++) {
        int destination = bags[i].destination;
        numBagsAtDestinations[destination]++;

        if (numBagsAtDestinations[destination] >= MAX_BAGS_PER_DESTINATION) {
            printf("Baggage carousel at destination %d is full. Retrying...\n", destination);
            bags[i].retries++;

            if (bags[i].retries >= MAX_RETRIES) {
                printf("Baggage lost for destination %d\n", destination);
            } else {
                bags[i].destination = rand() % NUM_DESTINATIONS;
            }
        } else {
            printf("Baggage delivered to destination %d\n", destination);
            numBagsAtDestinations[destination]++;
        }
    }

    return 0;
}