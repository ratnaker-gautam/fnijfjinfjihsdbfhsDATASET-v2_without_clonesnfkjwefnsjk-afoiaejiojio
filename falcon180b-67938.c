//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_HANDLERS 5

typedef struct {
    int destination;
    char *name;
    int weight;
} Bag;

Bag bags[NUM_BAGS];

void generateBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].name = (char*)malloc(20 * sizeof(char));
        sprintf(bags[i].name, "Bag %d", i+1);
        bags[i].weight = rand() % 50 + 1;
    }
}

void printBag(Bag bag) {
    printf("Name: %s\n", bag.name);
    printf("Destination: %d\n", bag.destination);
    printf("Weight: %d kg\n", bag.weight);
}

void handler(int id) {
    int numBagsHandled = 0;
    while (numBagsHandled < 10) {
        int bagIndex = rand() % NUM_BAGS;
        if (bags[bagIndex].destination == id) {
            printBag(bags[bagIndex]);
            numBagsHandled++;
        }
    }
}

int main() {
    srand(time(NULL));
    generateBags();

    for (int i = 0; i < NUM_HANDLERS; i++) {
        printf("Handler %d:\n", i+1);
        handler(i);
        printf("\n");
    }

    return 0;
}