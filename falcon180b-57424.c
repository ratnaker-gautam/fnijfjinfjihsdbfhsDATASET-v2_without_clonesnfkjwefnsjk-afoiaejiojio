//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define DELAY_TIME 2
#define BAG_SIZE 1

typedef struct {
    int carousel;
    int time;
} Bag;

void assignCarousel(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBags(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        printf("Bag %d assigned to carousel %d\n", i + 1, bags[i].carousel + 1);
    }
}

void simulate(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].time = rand() % DELAY_TIME + 1;
    }

    for (i = 0; i < numBags; i++) {
        printf("Bag %d will take %d seconds to arrive at carousel %d\n", i + 1, bags[i].time, bags[i].carousel + 1);
        sleep(bags[i].time);
    }

    printf("\nAll bags have arrived. Simulation complete.\n");
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];

    assignCarousel(bags, NUM_BAGS);
    printBags(bags, NUM_BAGS);
    simulate(bags, NUM_BAGS);

    return 0;
}