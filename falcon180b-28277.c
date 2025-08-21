//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 20
#define NUM_BAGGAGES 5
#define NUM_DESTINATIONS 10
#define NUM_PLANES 3

typedef struct {
    int id;
    int destination;
    int plane;
    int status;
} Baggage;

Baggage bags[NUM_BAGS];

void init() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        bags[i].plane = -1;
        bags[i].status = 0;
    }

    for (int i = 0; i < NUM_PLANES; i++) {
        printf("Plane %d arrived\n", i + 1);
        for (int j = 0; j < NUM_BAGGAGES; j++) {
            Baggage b = bags[rand() % NUM_BAGS];
            b.plane = i + 1;
            b.status = 1;
            bags[b.id - 1] = b;
        }
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 0) {
            printf("Bag %d waiting for plane\n", bags[i].id);
        } else if (bags[i].status == 1) {
            printf("Bag %d on plane %d to %d\n", bags[i].id, bags[i].plane, bags[i].destination);
        } else if (bags[i].status == 2) {
            printf("Bag %d lost\n", bags[i].id);
        }
    }
}

void move_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 1) {
            bags[i].status = 2;
            printf("Bag %d lost\n", bags[i].id);
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    print_bags();
    move_bags();
    return 0;
}