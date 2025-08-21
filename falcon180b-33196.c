//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(Bag b) {
    printf("Bag %d: Destination %d, Carousel %d\n", b.id, b.destination, b.carousel);
}

void sortBagsByDestination() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void sortBagsByCarousel() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].carousel < bags[i].carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    generateBags();
    printf("Unsorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    sortBagsByDestination();
    printf("\nSorted by destination:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    sortBagsByCarousel();
    printf("\nSorted by carousel:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}