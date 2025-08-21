//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 500
#define NUM_CAROUSELS 5
#define MAX_BAGS_PER_CAROUSEL 100
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
    int size;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int num_bags_per_carousel[NUM_CAROUSELS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
}

void distributeBags() {
    int total_bags = 0;

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i + 1;
        num_bags_per_carousel[i] = 0;
    }

    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;
        carousels[carousel] = i + 1;
        num_bags_per_carousel[carousel]++;
        total_bags++;

        if (num_bags_per_carousel[carousel] >= MAX_BAGS_PER_CAROUSEL) {
            carousels[carousel] = 0;
            num_bags_per_carousel[carousel] = 0;
        }
    }

    printf("Total bags: %d\n", total_bags);
}

void sortBagsBySize() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].size < bags[i].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void sortBagsByDestination() {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID %d, Destination %d, Carousel %d, Size %d\n", i + 1, bags[i].id, bags[i].destination, bags[i].carousel, bags[i].size);
    }
}

int main() {
    generateBags();
    distributeBags();
    sortBagsBySize();
    sortBagsByDestination();
    printBags();

    return 0;
}