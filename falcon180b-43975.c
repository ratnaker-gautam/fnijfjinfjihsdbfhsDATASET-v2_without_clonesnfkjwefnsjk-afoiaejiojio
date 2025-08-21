//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_SIZE 50
#define BAG_SIZE_RANGE 10
#define BAG_SIZE_INCREMENT 5
#define BAG_SIZE_MIN 20
#define BAG_SIZE_MAX 50
#define BAG_SIZE_AVERAGE 35
#define BAG_COUNT_MIN 1
#define BAG_COUNT_MAX 5
#define BAG_COUNT_AVERAGE 3
#define BAG_WEIGHT_MIN 5
#define BAG_WEIGHT_MAX 20
#define BAG_WEIGHT_AVERAGE 10
#define BAG_WEIGHT_INCREMENT 5
#define BAG_WEIGHT_RANGE 10

typedef struct {
    int id;
    int size;
    int weight;
} Bag;

void generateBag(Bag *bag) {
    bag->id = rand() % NUM_BAGS;
    bag->size = rand() % MAX_BAG_SIZE + BAG_SIZE_MIN;
    bag->weight = rand() % BAG_WEIGHT_RANGE + BAG_WEIGHT_MIN;
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    int numBags = rand() % BAG_COUNT_MAX + BAG_COUNT_MIN;
    int totalWeight = 0;

    printf("Generating %d bags...\n", numBags);

    for (int i = 0; i < numBags; i++) {
        generateBag(&bags[i]);
        totalWeight += bags[i].weight;
        printf("Bag %d: Size %d, Weight %d\n", bags[i].id, bags[i].size, bags[i].weight);
    }

    printf("\nTotal weight: %d\n", totalWeight);

    return 0;
}