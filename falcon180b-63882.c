//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 5

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];

void initialize() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
    }
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = i + 1;
    }
}

void display_bag(Bag bag) {
    printf("Bag ID: %d, Destination: %d\n", bag.id, bag.destination);
}

void sort_bags() {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    initialize();
    sort_bags();
    printf("Sorted bags:\n");
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        display_bag(bags[i]);
    }
    return 0;
}