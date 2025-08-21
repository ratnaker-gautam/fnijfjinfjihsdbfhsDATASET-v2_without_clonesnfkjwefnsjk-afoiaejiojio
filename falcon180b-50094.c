//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4

typedef struct {
    int carousel;
    int destination;
    int status;
} Bag;

void initBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 10;
        bags[i].status = 0;
    }
}

void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d: carousel %d, destination %d, status %d\n", i, bags[i].carousel, bags[i].destination, bags[i].status);
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    initBags(bags);
    printf("Initial baggage positions:\n");
    printBags(bags);

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < NUM_BAGS; j++) {
            if (bags[j].status == 0) {
                int newCarousel = rand() % NUM_CAROUSELS;
                while (newCarousel == bags[j].carousel) {
                    newCarousel = rand() % NUM_CAROUSELS;
                }
                bags[j].carousel = newCarousel;
                bags[j].status = 1;
            }
        }
        printf("\nBaggage movement %d:\n", i + 1);
        printBags(bags);
        sleep(1);
    }

    return 0;
}