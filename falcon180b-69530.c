//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 10
#define BAG_WEIGHT_LIMIT 50
#define BAG_VALUE_LIMIT 1000

typedef struct {
    int id;
    int weight;
    int value;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(0));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].value = rand() % BAG_VALUE_LIMIT + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Weight: %d kg\n", bag.weight);
    printf("Value: $%d\n", bag.value);
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int numOverweightBags = 0;
    int numOverValueBags = 0;
    int numStolenBags = 0;
    int numDelayedBags = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].weight > BAG_WEIGHT_LIMIT) {
            numOverweightBags++;
        }
        if (bags[i].value > BAG_VALUE_LIMIT) {
            numOverValueBags++;
        }
        if (rand() % 10 == 0) {
            numStolenBags++;
        }
        if (rand() % 5 == 0) {
            numDelayedBags++;
        }
    }

    printf("Number of overweight bags: %d\n", numOverweightBags);
    printf("Number of overvalue bags: %d\n", numOverValueBags);
    printf("Number of stolen bags: %d\n", numStolenBags);
    printf("Number of delayed bags: %d\n", numDelayedBags);

    return 0;
}