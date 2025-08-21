//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initializeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Destination %d\n", bag.id, bag.destination);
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

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = bags[i].destination - 1;
        carousels[carousel]++;
        printf("Bag %d placed on carousel %d\n", bags[i].id, carousel + 1);
    }
}

int main() {
    srand(time(NULL));
    initializeBags();
    sortBags();
    distributeBags();

    return 0;
}