//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define MAX_BAGS_PER_CAROUSEL 50
#define BAGS_PER_FLIGHT (NUM_BAGS / NUM_CAROUSELS)
#define MAX_BAG_WEIGHT 50
#define BAG_WEIGHT_RANGE (1, MAX_BAG_WEIGHT)

typedef struct {
    int weight;
    int carousel;
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].carousel = i % NUM_CAROUSELS;
    }
}

void sortBags(Bag bags[NUM_BAGS], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags(Bag bags[NUM_BAGS], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Weight %d, Carousel %d\n", i + 1, bags[i].weight, bags[i].carousel + 1);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags, NUM_BAGS);
    printBags(bags, NUM_BAGS);

    return 0;
}