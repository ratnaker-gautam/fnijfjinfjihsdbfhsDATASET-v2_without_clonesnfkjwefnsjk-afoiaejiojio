//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_BAG_TYPES 10
#define MAX_BAG_WEIGHT 50
#define MAX_BAG_VALUE 100000

typedef struct {
    int id;
    int type;
    int weight;
    int value;
} Bag;

Bag bags[MAX_BAGS];
int numBags = 0;

void generateBag() {
    int type = rand() % MAX_BAG_TYPES;
    int weight = rand() % MAX_BAG_WEIGHT + 1;
    int value = rand() % MAX_BAG_VALUE;

    bags[numBags] = (Bag) {
       .id = numBags + 1,
       .type = type,
       .weight = weight,
       .value = value
    };

    numBags++;
}

void printBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Type: %d\n", bag.type);
    printf("Weight: %d kg\n", bag.weight);
    printf("Value: $%d\n\n", bag.value);
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        generateBag();
    }

    printf("Total number of bags: %d\n", numBags);

    return 0;
}