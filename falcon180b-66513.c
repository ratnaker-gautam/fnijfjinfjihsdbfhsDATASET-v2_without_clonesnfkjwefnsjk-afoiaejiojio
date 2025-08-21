//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define MAX_BAGS_PER_CAROUSEL 25

typedef struct {
    int id;
    int carousel;
    int destination;
    char status;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = -1;
        bags[i].destination = -1;
        bags[i].status = 'A';
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Carousel: %d\n", bag.carousel);
    printf("Destination: %d\n", bag.destination);
    printf("Status: %c\n", bag.status);
}

void distributeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;
        int j;
        for (j = 0; j < MAX_BAGS_PER_CAROUSEL && j < NUM_BAGS; j++) {
            if (bags[i].carousel == -1 && bags[j].carousel == -1) {
                bags[i].carousel = carousel;
                bags[j].carousel = carousel;
                break;
            }
        }
    }
}

void sortBagsByDestination() {
    int i, j;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void loadBagsOntoPlane(int destination) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination && bags[i].status == 'C') {
            bags[i].status = 'L';
        }
    }
}

void unloadBagsFromPlane(int destination) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == destination && bags[i].status == 'L') {
            bags[i].status = 'A';
        }
    }
}

int main() {
    srand(time(NULL));
    initializeBags();
    distributeBags();
    sortBagsByDestination();
    int source, destination;
    printf("Enter source airport code: ");
    scanf("%d", &source);
    printf("Enter destination airport code: ");
    scanf("%d", &destination);
    loadBagsOntoPlane(destination);
    unloadBagsFromPlane(source);
    return 0;
}