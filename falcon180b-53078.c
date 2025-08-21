//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 50

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[MAX_BAGS];
int numBags;

void initBags() {
    srand(time(NULL));
    numBags = rand() % MAX_BAGS + 1;
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for Carousel %d\n", bag.id, bag.destination);
}

void moveBag(int from, int to) {
    Bag bag = bags[from];
    bags[from] = bags[to];
    bags[to] = bag;
}

void sortBags() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                moveBag(i, j);
            }
        }
    }
}

void printCarousel(int carousel) {
    printf("Carousel %d:\n", carousel);
    for (int i = 0; i < numBags; i++) {
        if (bags[i].destination == carousel) {
            printBag(bags[i]);
        }
    }
}

int main() {
    initBags();
    sortBags();
    for (int i = 1; i <= NUM_CAROUSELS; i++) {
        printCarousel(i);
    }
    return 0;
}