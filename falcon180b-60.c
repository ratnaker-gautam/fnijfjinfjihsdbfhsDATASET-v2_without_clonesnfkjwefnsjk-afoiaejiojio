//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_DESTINATIONS 20
#define MAX_BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
} Plane;

typedef struct {
    int id;
    int size;
    int plane_id;
    int destination_id;
} Bag;

Bag bags[MAX_BAGS];
Plane planes[MAX_PLANES];
char destinations[MAX_DESTINATIONS][20];

void generateBags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        bags[i].plane_id = -1;
        bags[i].destination_id = -1;
    }
}

void generatePlanes() {
    int i;
    for (i = 0; i < MAX_PLANES; i++) {
        planes[i].id = i + 1;
        strcpy(planes[i].destination, "");
    }
}

void generateDestinations() {
    int i;
    for (i = 0; i < MAX_DESTINATIONS; i++) {
        sprintf(destinations[i], "Destination %d", i + 1);
    }
}

void assignBagsToPlanes() {
    int i, j;
    for (i = 0; i < MAX_BAGS; i++) {
        if (bags[i].plane_id == -1) {
            for (j = 0; j < MAX_PLANES; j++) {
                if (strlen(planes[j].destination) == 0) {
                    bags[i].plane_id = j + 1;
                    strcpy(planes[j].destination, destinations[rand() % MAX_DESTINATIONS]);
                    break;
                }
            }
        }
    }
}

void sortBagsBySize() {
    int i, j;
    Bag temp;
    for (i = 0; i < MAX_BAGS - 1; i++) {
        for (j = 0; j < MAX_BAGS - i - 1; j++) {
            if (bags[j].size > bags[j + 1].size) {
                temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void printBags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Size %d, Plane ID %d, Destination ID %d\n", i + 1, bags[i].size, bags[i].plane_id, bags[i].destination_id);
    }
}

void main() {
    srand(time(0));
    generateBags();
    generatePlanes();
    generateDestinations();
    assignBagsToPlanes();
    sortBagsBySize();
    printBags();
}