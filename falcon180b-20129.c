//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_DESTINATIONS 5
#define NUM_CAROUSELS 3

typedef struct {
    int id;
    char destination;
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % NUM_DESTINATIONS);
    }
}

void printBag(const Bag *bag) {
    printf("Bag %d is destined for %c\n", bag->id, bag->destination);
}

void sortBags(Bag bags[NUM_BAGS], char destinations[NUM_DESTINATIONS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int j;
        for (j = 0; j < NUM_DESTINATIONS; j++) {
            if (destinations[j] == bags[i].destination) {
                break;
            }
        }
        bags[i].id = j + 1;
    }
}

void loadCarousel(Bag bags[NUM_BAGS], int carouselNum) {
    printf("Loading carousel %d...\n", carouselNum);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + carouselNum) {
            printf("Bag %d loaded onto carousel %d\n", bags[i].id, carouselNum);
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generateBags(bags);

    char destinations[NUM_DESTINATIONS] = {'A', 'B', 'C', 'D', 'E'};

    sortBags(bags, destinations);

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        loadCarousel(bags, i);
    }

    return 0;
}