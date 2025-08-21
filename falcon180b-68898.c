//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLANES 10
#define NUM_DESTINATIONS 20

typedef struct {
    int id;
    char destination;
} Bag;

typedef struct {
    int id;
    int capacity;
    int numBags;
} Plane;

Bag bags[NUM_BAGS];
Plane planes[NUM_PLANES];

void generateBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % 26);
    }
}

void generatePlanes() {
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i].id = i + 1;
        planes[i].capacity = rand() % 50 + 50;
        planes[i].numBags = 0;
    }
}

void assignBagsToPlanes() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int planeId = rand() % NUM_PLANES;
        if (planes[planeId].numBags < planes[planeId].capacity) {
            planes[planeId].numBags++;
            bags[i].destination = planes[planeId].id;
        }
    }
}

void printBagInfo(Bag bag) {
    printf("Bag ID: %d, Destination: %c\n", bag.id, bag.destination);
}

void printPlaneInfo(Plane plane) {
    printf("Plane ID: %d, Capacity: %d, Number of Bags: %d\n", plane.id, plane.capacity, plane.numBags);
}

int main() {
    srand(time(NULL));
    generateBags();
    generatePlanes();
    assignBagsToPlanes();

    printf("Bag Information:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBagInfo(bags[i]);
    }

    printf("\nPlane Information:\n");
    for (int i = 0; i < NUM_PLANES; i++) {
        printPlaneInfo(planes[i]);
    }

    return 0;
}