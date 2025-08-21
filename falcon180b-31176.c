//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4

typedef struct {
    char destination[20];
    int carousel;
} Bag;

void initBags() {
    Bag bags[NUM_BAGS];
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination[0] = '\0';
        bags[i].carousel = -1;
    }
}

void printBags() {
    Bag bags[NUM_BAGS];
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d: Destination: %s, Carousel: %d\n", i, bags[i].destination, bags[i].carousel);
    }
}

void assignBags() {
    Bag bags[NUM_BAGS];
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination[0] = '\0';
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void sortBags() {
    Bag bags[NUM_BAGS];
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (strcmp(bags[i].destination, bags[j].destination) > 0) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    initBags();
    assignBags();
    sortBags();
    printBags();
    return 0;
}