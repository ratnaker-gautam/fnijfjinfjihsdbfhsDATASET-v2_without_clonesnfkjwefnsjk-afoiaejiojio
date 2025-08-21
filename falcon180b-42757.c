//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_BAG_TYPES 10
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_SIZE 100
#define MAX_BAG_VALUE 1000

typedef struct {
    int id;
    int type;
    int weight;
    int size;
    int value;
    int destination;
} Bag;

Bag bags[MAX_BAGS];
int numBags;

void generateBag() {
    int type = rand() % MAX_BAG_TYPES;
    int weight = rand() % MAX_BAG_WEIGHT + 1;
    int size = rand() % MAX_BAG_SIZE + 1;
    int value = rand() % MAX_BAG_VALUE + 1;
    int destination = rand() % 100;

    Bag bag;
    bag.id = numBags;
    bag.type = type;
    bag.weight = weight;
    bag.size = size;
    bag.value = value;
    bag.destination = destination;

    bags[numBags] = bag;
    numBags++;
}

void printBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Type: %d\n", bag.type);
    printf("Weight: %d kg\n", bag.weight);
    printf("Size: %d liters\n", bag.size);
    printf("Value: $%d\n", bag.value);
    printf("Destination: %d\n", bag.destination);
}

void sortBags(int (*compare)(const void *, const void *)) {
    qsort(bags, numBags, sizeof(Bag), compare);
}

int compareWeight(const void *a, const void *b) {
    Bag bagA = *(Bag *)a;
    Bag bagB = *(Bag *)b;

    if (bagA.weight > bagB.weight) {
        return 1;
    } else if (bagA.weight < bagB.weight) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < numBags; i++) {
        generateBag();
    }

    printf("Unsorted bags:\n");
    for (i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBags(compareWeight);

    printf("\nSorted by weight:\n");
    for (i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    return 0;
}