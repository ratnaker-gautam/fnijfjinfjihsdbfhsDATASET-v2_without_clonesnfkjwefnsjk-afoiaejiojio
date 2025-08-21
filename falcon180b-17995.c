//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
}

void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", bags[i].id, bags[i].destination, bags[i].carousel);
    }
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
    int currentCarousel = 1;
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == -1) {
            bags[i].carousel = currentCarousel;
            currentCarousel = (currentCarousel % NUM_CAROUSELS) + 1;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printf("Initial bag distribution:\n");
    printBags(bags);
    sortBags(bags);
    distributeBags(bags);
    printf("\nFinal bag distribution:\n");
    printBags(bags);
    return 0;
}