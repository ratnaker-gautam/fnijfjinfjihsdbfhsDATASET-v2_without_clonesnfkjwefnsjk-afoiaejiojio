//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAGS 500
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    srand(time(0));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % 26 + 1; // A-Z destinations
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Carousel %d -> Destination %c\n", bag.id, bag.carousel, 'A' + bag.destination - 1);
}

void sortBagsByCarousel() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Distributing Bag %d...\n", bags[i].id);
        sleep(1);
    }
}

int main() {
    generateBags();
    sortBagsByCarousel();
    distributeBags();

    return 0;
}