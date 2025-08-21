//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define TIME_PER_BAG 5

typedef struct {
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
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

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", i + 1, bags[i].destination, bags[i].carousel);
    }
}

void handleBag(Bag bags[], int numBags, int bagIndex) {
    int destination = bags[bagIndex].destination;
    int carousel = bags[bagIndex].carousel;

    printf("Handling bag with destination %d and carousel %d...\n", destination, carousel);

    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < TIME_PER_BAG) {
        printf(".");
    }

    printf("\nBag handled successfully!\n");
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS);
    printBags(bags, NUM_BAGS);

    for (int i = 0; i < NUM_BAGS; i++) {
        handleBag(bags, NUM_BAGS, i);
    }

    return 0;
}