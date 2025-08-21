//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int carousel;
    int destination;
    int status;
} Bag;

void initializeBags(Bag* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 10;
        bags[i].status = 0;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Carousel %d, Destination %d, Status %d\n", bag.carousel, bag.destination, bag.status);
}

void transferBags(Bag* bags, int sourceCarousel, int destCarousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == sourceCarousel && bags[i].status == 0) {
            bags[i].carousel = destCarousel;
            bags[i].status = 1;
        }
    }
}

void sortBags(Bag* bags) {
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

int main() {
    srand(time(0));
    Bag bags[NUM_BAGS];
    initializeBags(bags);

    printf("Initial bag locations:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    transferBags(bags, 0, 1);
    printf("\nAfter transferring bags from carousel 0 to carousel 1:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    sortBags(bags);
    printf("\nAfter sorting bags by destination:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}