//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_SIZE 50
#define NUM_BAGGAGES 5

typedef struct {
    int id;
    int size;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: %d\n", bags[i].id, bags[i].size);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    printBags(bags, NUM_BAGS);

    Bag baggage[NUM_BAGGAGES];
    for (int i = 0; i < NUM_BAGGAGES; i++) {
        baggage[i].id = i + 1;
        baggage[i].size = 0;
    }

    int numBagsInBaggage = 0;
    for (int i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = 0; j < NUM_BAGGAGES; j++) {
            if (baggage[j].size + bags[i].size <= MAX_BAG_SIZE) {
                baggage[j].size += bags[i].size;
                break;
            }
        }
        if (j == NUM_BAGGAGES) {
            printf("Bag %d cannot fit in any baggage.\n", bags[i].id);
        } else {
            numBagsInBaggage++;
        }
    }

    printf("Total number of bags in baggage: %d\n", numBagsInBaggage);

    return 0;
}