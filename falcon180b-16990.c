//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4

typedef struct {
    char tag[10];
    int carousel;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void initBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].tag[0] = '\0';
        bags[i].carousel = -1;
        bags[i].status = 0;
    }
    numBags = 0;
}

void generateBag() {
    char tag[10];
    sprintf(tag, "B%d", numBags + 1);
    bags[numBags].tag[0] = tag[0];
    bags[numBags].carousel = rand() % NUM_CAROUSELS;
    bags[numBags].status = 0;
    numBags++;
}

void printBag(int index) {
    printf("Tag: %s\n", bags[index].tag);
    printf("Carousel: %d\n", bags[index].carousel);
    printf("Status: %d\n", bags[index].status);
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

int main() {
    srand(time(NULL));
    initBags();
    for (int i = 0; i < 10; i++) {
        generateBag();
    }
    printBag(0);
    sortBagsByCarousel();
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(i);
    }
    return 0;
}