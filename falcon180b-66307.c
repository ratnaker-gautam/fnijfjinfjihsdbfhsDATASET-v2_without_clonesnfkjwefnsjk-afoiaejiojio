//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

void initBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Destination %d, Carousel %d\n", bag.id, bag.destination, bag.carousel);
}

void moveBag(Bag bags[], int fromCarousel, int toCarousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == fromCarousel && bags[i].destination == toCarousel) {
            bags[i].carousel = toCarousel;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    initBags(bags);

    int carousels[NUM_CAROUSELS];
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i + 1;
    }

    int numMoves = 0;
    while (numMoves < NUM_BAGS) {
        int fromCarousel = rand() % NUM_CAROUSELS;
        int toCarousel = rand() % NUM_CAROUSELS;

        moveBag(bags, fromCarousel, toCarousel);
        numMoves++;

        printf("Moved bag from carousel %d to carousel %d\n", fromCarousel, toCarousel);
    }

    return 0;
}