//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[MAX_BAGS];
int numBags;

void init() {
    srand(time(NULL));
    numBags = rand() % MAX_BAGS + 1;
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % MAX_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d: Destination %d, Carousel %d\n", bag.id, bag.destination, bag.carousel);
}

void moveBag(int from, int to) {
    Bag bag = bags[from];
    bag.carousel = to;
    bags[to] = bag;
    bags[from] = bags[numBags - 1];
    numBags--;
}

int main() {
    init();
    int currentCarousel = 1;
    while (numBags > 0) {
        printf("Carousel %d:\n", currentCarousel);
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].carousel == currentCarousel && bags[i].destination == currentCarousel) {
                printf("Bag %d: Destination %d, Carousel %d\n", bags[i].id, bags[i].destination, bags[i].carousel);
            }
        }
        currentCarousel++;
        if (currentCarousel > MAX_CAROUSELS) {
            currentCarousel = 1;
        }
    }
    return 0;
}