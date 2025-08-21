//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WEIGHT 50
#define MAX_SIZE 100
#define MAX_VALUE 10000

typedef struct {
    int weight;
    int size;
    int value;
} Bag;

void generateBags(Bag* bags) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT + 1;
        bags[i].size = rand() % MAX_SIZE + 1;
        bags[i].value = rand() % MAX_VALUE + 1;
    }
}

void printBag(Bag* bag) {
    printf("Weight: %d\n", bag->weight);
    printf("Size: %d\n", bag->size);
    printf("Value: $%d\n", bag->value);
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int numOverweight = 0;
    int numOversized = 0;
    int numOverValued = 0;
    int totalValue = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].weight > MAX_WEIGHT) {
            numOverweight++;
        }
        if (bags[i].size > MAX_SIZE) {
            numOversized++;
        }
        if (bags[i].value > MAX_VALUE) {
            numOverValued++;
        }
        totalValue += bags[i].value;
    }

    printf("Number of overweight bags: %d\n", numOverweight);
    printf("Number of oversized bags: %d\n", numOversized);
    printf("Number of overvalued bags: %d\n", numOverValued);
    printf("Total value of all bags: $%d\n", totalValue);

    return 0;
}