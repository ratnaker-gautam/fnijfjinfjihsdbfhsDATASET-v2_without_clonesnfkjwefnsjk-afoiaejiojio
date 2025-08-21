//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_SIZE 3

typedef struct {
    int bag_id;
    int bag_type;
    int bag_size;
    int plane_id;
    int destination;
} Bag;

typedef struct {
    int plane_id;
    int num_bags;
} Plane;

Bag bags[MAX_BAGS];
Plane planes[MAX_PLANES];

int main() {
    srand(time(NULL));
    int i, j, k;

    // Generate random bags
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].bag_type = rand() % MAX_BAG_TYPES + 1;
        bags[i].bag_size = rand() % MAX_BAG_SIZE + 1;
        bags[i].plane_id = 0;
        bags[i].destination = rand() % 10 + 1;
    }

    // Generate random planes
    for (i = 0; i < MAX_PLANES; i++) {
        planes[i].plane_id = i + 1;
        planes[i].num_bags = 0;
    }

    // Assign bags to planes
    for (i = 0; i < MAX_BAGS; i++) {
        j = rand() % MAX_PLANES;
        if (planes[j].num_bags < MAX_BAGS) {
            planes[j].num_bags++;
            bags[i].plane_id = j + 1;
        } else {
            i--;
        }
    }

    // Print bag information for each plane
    for (i = 0; i < MAX_PLANES; i++) {
        printf("Plane %d has %d bags:\n", i + 1, planes[i].num_bags);
        for (j = 0; j < MAX_BAGS; j++) {
            if (bags[j].plane_id == i + 1) {
                printf("  Bag %d: Type %d, Size %d, Destination %d\n", bags[j].bag_id, bags[j].bag_type, bags[j].bag_size, bags[j].destination);
            }
        }
    }

    return 0;
}