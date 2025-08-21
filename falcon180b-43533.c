//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 3;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Carousel %d -> Destination %d\n", bag.id, bag.carousel, bag.destination);
}

void sortBagsByCarousel(int carousel) {
    Bag temp;
    int j;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            for (j = i + 1; j < NUM_BAGS; j++) {
                if (bags[j].carousel == carousel) {
                    if (bags[i].destination > bags[j].destination) {
                        temp = bags[i];
                        bags[i] = bags[j];
                        bags[j] = temp;
                    }
                }
            }
        }
    }
}

void printSortedBags(int carousel) {
    printf("Sorted bags on carousel %d:\n", carousel);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            printBag(bags[i]);
        }
    }
}

int main() {
    generateBags();
    sortBagsByCarousel(1);
    printSortedBags(1);

    return 0;
}