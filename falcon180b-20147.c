//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define DELAY 2

typedef struct {
    int carousel;
    int destination;
    int arrived;
    int delayed;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].arrived = 0;
        bags[i].delayed = rand() % DELAY;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Carousel %d -> Destination %d, Arrived: %d, Delayed: %d\n",
           bag.destination, bag.carousel, bag.destination, bag.arrived, bag.delayed);
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int i, j, k;
    for (i = 0; i < NUM_BAGS; i++) {
        for (j = 0; j < DELAY; j++) {
            for (k = 0; k < NUM_BAGS; k++) {
                if (k!= i && bags[k].arrived == 0 && bags[k].delayed == j) {
                    bags[k].arrived = 1;
                    printf("Bag %d arrived at carousel %d\n", bags[k].destination, bags[k].carousel);
                }
            }
            sleep(1);
        }
        if (bags[i].arrived == 0) {
            printf("Bag %d is delayed\n", bags[i].destination);
        }
    }

    return 0;
}