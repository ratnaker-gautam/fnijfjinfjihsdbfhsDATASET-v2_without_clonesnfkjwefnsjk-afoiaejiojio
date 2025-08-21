//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    int carousel;
    int destination;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initBags() {
    int i;
    srand(time(0));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d, Destination: %d, Size: %d\n", bag.id, bag.destination, bag.size);
}

void sortBags(Bag bags[], int n) {
    int i, j;
    Bag temp;

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (bags[j].destination > bags[j + 1].destination) {
                temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void distributeBags() {
    int i, j;

    for (i = 0; i < NUM_BAGS; i++) {
        j = bags[i].destination - 1;
        carousels[j] += bags[i].size;
        printf("Bag %d placed on Carousel %d\n", bags[i].id, j + 1);
    }
}

int main() {
    int i;

    initBags();
    sortBags(bags, NUM_BAGS);
    distributeBags();

    return 0;
}