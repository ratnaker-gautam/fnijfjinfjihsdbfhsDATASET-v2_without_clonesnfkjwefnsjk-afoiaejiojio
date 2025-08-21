//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLANES 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int planes[NUM_PLANES];
int carousels[NUM_CAROUSELS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 26 + 'A';
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Bag %d is destined for %c and is on carousel %d\n", bag.id, bag.destination, bag.carousel);
}

void printPlane(int plane) {
    printf("Plane %d has arrived\n", plane);
}

void printCarousel(int carousel) {
    printf("Carousel %d is ready to unload\n", carousel);
}

void unloadPlane(int plane, int carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' && bags[i].carousel == carousel) {
            printBag(bags[i]);
            bags[i].carousel = -1;
        }
    }
}

int main() {
    generateBags();

    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i] = i + 1;
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i + 1;
    }

    int currentPlane = 0;
    int currentCarousel = 0;

    while (currentPlane < NUM_PLANES) {
        printPlane(planes[currentPlane]);
        currentPlane++;

        while (currentCarousel < NUM_CAROUSELS) {
            printCarousel(carousels[currentCarousel]);
            currentCarousel++;

            unloadPlane(planes[currentPlane - 1], carousels[currentCarousel - 1]);
        }
    }

    return 0;
}