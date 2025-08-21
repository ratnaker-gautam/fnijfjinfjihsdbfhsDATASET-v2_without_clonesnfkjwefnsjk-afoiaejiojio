//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];

void initialize() {
    // Initialize bags with random IDs and destinations
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = rand() % NUM_BAGS;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0; // Not yet on conveyor belt
    }

    // Initialize destinations with random characters
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = rand() % 26 + 'A';
    }
}

void print_bag_status(Bag bag) {
    printf("Bag %d: ", bag.id);
    if (bag.status == 0) {
        printf("Not on conveyor belt\n");
    } else if (bag.status == 1) {
        printf("On conveyor belt\n");
    } else if (bag.status == 2) {
        printf("At destination %c\n", bag.destination);
    }
}

void move_bag(Bag bag) {
    if (bag.status == 0) {
        bag.status = 1;
        printf("Bag %d placed on conveyor belt\n", bag.id);
    } else if (bag.status == 1) {
        bag.status = 2;
        printf("Bag %d arrived at destination %c\n", bag.id, bag.destination);
    }
}

int main() {
    srand(time(NULL));
    initialize();

    int num_iterations = 0;
    while (num_iterations < NUM_BAGS * 10) {
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 0) {
                move_bag(bags[i]);
            }
        }
        num_iterations++;
    }

    return 0;
}