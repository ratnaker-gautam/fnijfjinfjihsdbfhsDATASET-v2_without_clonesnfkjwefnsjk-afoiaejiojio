//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GATES 8
#define NUM_BAGS 1000
#define NUM_DESTINATIONS 20
#define MAX_BAG_SIZE 10

typedef struct {
    int gate;
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int gates[NUM_GATES];
int destinations[NUM_DESTINATIONS];

void init() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].gate = rand() % NUM_GATES;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
    }
    for (i = 0; i < NUM_GATES; i++) {
        gates[i] = rand() % NUM_DESTINATIONS;
    }
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = i;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Gate %d -> Destination %d, Size %d\n", bag.size, bag.gate, bag.destination, bag.size);
}

void sort_bags(Bag bags[], int n) {
    int i, j;
    Bag temp;
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    int i, j;
    init();
    sort_bags(bags, NUM_BAGS);
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Gate %d -> Destination %d, Size %d\n", bags[i].size, bags[i].gate, bags[i].destination, bags[i].size);
    }
    return 0;
}