//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_PASSENGERS 100
#define NUM_PLANES 10

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

typedef struct {
    int id;
    int num_bags;
    int capacity;
    int status;
} Plane;

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    Plane planes[NUM_PLANES];
    int passengers[NUM_PASSENGERS];

    // Generate random bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_PLANES + 1;
        bags[i].status = 0;
    }

    // Generate random passengers
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i] = rand() % NUM_PLANES + 1;
    }

    // Initialize planes
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i].id = i + 1;
        planes[i].num_bags = 0;
        planes[i].capacity = rand() % (NUM_BAGS / NUM_PLANES) + 1;
        planes[i].status = 0;
    }

    // Load bags onto planes
    for (int i = 0; i < NUM_BAGS; i++) {
        int plane_id = bags[i].destination;
        if (planes[plane_id - 1].num_bags < planes[plane_id - 1].capacity) {
            planes[plane_id - 1].num_bags++;
            bags[i].status = 1;
        }
    }

    // Assign passengers to planes
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        int plane_id = passengers[i];
        planes[plane_id - 1].num_bags++;
    }

    // Print status
    printf("Baggage handling status:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 1) {
            printf("Bag %d loaded onto plane %d\n", bags[i].id, bags[i].destination);
        } else {
            printf("Bag %d not loaded\n", bags[i].id);
        }
    }

    return 0;
}