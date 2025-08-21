//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].id = rand() % 1000;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].carousel = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d, Destination: %d\n", bag.id, bag.destination);
}

void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void assignCarousels(Bag bags[], int numBags) {
    int carouselCount[NUM_CAROUSELS] = {0};
    for (int i = 0; i < numBags; i++) {
        carouselCount[bags[i].destination]++;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        for (int j = 0; j < carouselCount[i]; j++) {
            bags[j].carousel = i;
        }
    }
}

void printCarousel(int carousel, Bag bags[], int numBags) {
    printf("Carousel %d:\n", carousel);
    for (int i = 0; i < numBags; i++) {
        if (bags[i].carousel == carousel) {
            printBag(bags[i]);
        }
    }
}

int main() {
    Bag bags[MAX_BAGS];
    int numBags = rand() % MAX_BAGS + 1;
    generateBags(bags, numBags);
    sortBags(bags, numBags);
    assignCarousels(bags, numBags);
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printCarousel(i, bags, numBags);
    }
    return 0;
}