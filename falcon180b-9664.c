//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 5
#define NUM_HANDLERS 10
#define NUM_PLANES 5
#define NUM_ROUNDS 10

typedef struct {
    char destination;
    int plane_id;
    int handler_id;
} BAG;

typedef struct {
    char name[20];
    int id;
    int num_bags;
} HANDLER;

typedef struct {
    char name[20];
    int id;
    int num_bags;
} PLANE;

BAG bags[NUM_BAGS];
HANDLER handlers[NUM_HANDLERS];
PLANE planes[NUM_PLANES];

int main() {
    srand(time(NULL));
    for (int i = 0; i < NUM_HANDLERS; i++) {
        handlers[i].id = i + 1;
        handlers[i].num_bags = 0;
        sprintf(handlers[i].name, "Handler %d", i + 1);
    }
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i].id = i + 1;
        planes[i].num_bags = 0;
        sprintf(planes[i].name, "Plane %d", i + 1);
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = 'A' + rand() % NUM_DESTINATIONS;
        bags[i].plane_id = rand() % NUM_PLANES + 1;
        bags[i].handler_id = rand() % NUM_HANDLERS + 1;
    }
    for (int round = 1; round <= NUM_ROUNDS; round++) {
        printf("Round %d:\n", round);
        for (int i = 0; i < NUM_HANDLERS; i++) {
            printf("Handler %d has %d bags\n", i + 1, handlers[i].num_bags);
        }
        for (int i = 0; i < NUM_PLANES; i++) {
            printf("Plane %d has %d bags\n", i + 1, planes[i].num_bags);
        }
        for (int i = 0; i < NUM_BAGS; i++) {
            printf("Bag %c is on Plane %d and will be handled by %s\n", bags[i].destination, bags[i].plane_id, handlers[bags[i].handler_id - 1].name);
        }
    }
    return 0;
}