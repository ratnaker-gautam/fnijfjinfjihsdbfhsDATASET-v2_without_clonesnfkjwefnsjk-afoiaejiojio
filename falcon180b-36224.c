//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int carousel;
    int position;
    int destination;
    int arrived;
} Bag;

void initializeBags(Bag bags[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = rand() % BAG_SIZE;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].arrived = 0;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Carousel %d, Position %d, Destination %d, Arrived %d\n",
        bag.carousel, bag.position, bag.destination, bag.arrived);
}

void moveBag(Bag bags[], int fromCarousel, int toCarousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == fromCarousel && bags[i].destination == toCarousel) {
            bags[i].arrived = 1;
            break;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initializeBags(bags);

    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    for (j = 0; j < 10; j++) {
        int fromCarousel = rand() % NUM_CAROUSELS;
        int toCarousel = rand() % NUM_CAROUSELS;
        moveBag(bags, fromCarousel, toCarousel);
    }

    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}