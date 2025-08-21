//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void sortBagsByDestination() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int j = i;
        while (j > 0 && bags[j].destination < bags[j - 1].destination) {
            Bag temp = bags[j];
            bags[j] = bags[j - 1];
            bags[j - 1] = temp;
            j--;
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d -> %d\n", bags[i].id, bags[i].carousel, bags[i].destination);
    }
}

int main() {
    generateBags();
    sortBagsByDestination();
    printBags();

    return 0;
}