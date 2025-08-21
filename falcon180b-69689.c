//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_VALUE 1000

typedef struct {
    int weight;
    int value;
    char destination;
} Bag;

Bag bags[NUM_BAGS];
int numBags;

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].value = rand() % MAX_BAG_VALUE + 1;
        bags[i].destination = 'A' + rand() % NUM_DESTINATIONS;
    }
    numBags = NUM_BAGS;
}

void printBag(Bag bag) {
    printf("Weight: %d\n", bag.weight);
    printf("Value: %d\n", bag.value);
    printf("Destination: %c\n", bag.destination);
}

void sortBagsByWeight() {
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

void sortBagsByValue() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].value > bags[j].value) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    generateBags();
    printf("Unsorted Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }
    sortBagsByWeight();
    printf("\nSorted by Weight:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }
    sortBagsByValue();
    printf("\nSorted by Value:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }
    return 0;
}