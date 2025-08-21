//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 5

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];

void initBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void printBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d, Position %d\n", bags[i].id, bags[i].carousel, bags[i].position);
    }
}

void moveBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position < BAG_SIZE - 1) {
            bags[i].position++;
        } else {
            bags[i].carousel = (bags[i].carousel + 1) % NUM_CAROUSELS;
            bags[i].position = 0;
        }
    }
}

int main() {
    srand(time(NULL));
    initBags();

    while (1) {
        printf("Current status:\n");
        printBags();
        moveBags();
        printf("\n");
        sleep(1);
    }

    return 0;
}