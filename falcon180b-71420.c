//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % 26);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for %c and is on carousel %d.\n", bag.id, bag.destination, bag.carousel);
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d has been placed on carousel %d.\n", bags[i].id, bags[i].carousel);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    distributeBags(bags);

    return 0;
}