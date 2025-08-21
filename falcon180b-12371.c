//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define NUM_BAGS_PER_CAROUSEL 100
#define NUM_DESTINATIONS 20
#define MAX_BAG_SIZE 50

typedef struct {
    int carousel;
    int destination;
    int size;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
}

void sortBagsBySize(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].size > bags[j].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Carousel %d, Destination %d, Size %d\n", i, bags[i].carousel, bags[i].destination, bags[i].size);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBagsBySize(bags, NUM_BAGS);
    printBags(bags, NUM_BAGS);
    return 0;
}