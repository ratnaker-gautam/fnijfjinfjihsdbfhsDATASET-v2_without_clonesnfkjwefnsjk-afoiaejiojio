//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define BAG_SIZE 10
#define CONVEYOR_SPEED 2

typedef struct {
    int id;
    int conveyor;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].conveyor = rand() % NUM_CONVEYORS;
        bags[i].destination = rand() % NUM_CONVEYORS;
        numBags++;
    }
}

void moveBags() {
    for (int i = 0; i < numBags; i++) {
        if (bags[i].conveyor == bags[i].destination) {
            printf("Bag %d has reached its destination on conveyor %d.\n", bags[i].id, bags[i].conveyor);
            numBags--;
        } else {
            bags[i].conveyor++;
            if (bags[i].conveyor == NUM_CONVEYORS) {
                bags[i].conveyor = 0;
            }
        }
    }
}

int main() {
    generateBags();
    while (numBags > 0) {
        moveBags();
        sleep(1);
    }
    return 0;
}