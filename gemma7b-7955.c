//Gemma-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSENGERS 100
#define MAX_BAGS 20
#define MAX_WEIGHT 50

typedef struct Passenger {
    char name[50];
    int numBags;
    int totalWeight;
} Passenger;

typedef struct Bag {
    char label[20];
    int weight;
} Bag;

Passenger passengers[MAX_PASSENGERS];
Bag bags[MAX_BAGS];

void calculateTotalWeight(Passenger *passenger) {
    int i = 0;
    passenger->totalWeight = 0;
    for (i = 0; i < passenger->numBags; i++) {
        passenger->totalWeight += bags[i].weight;
    }
}

void checkBaggageWeight(Passenger *passenger) {
    if (passenger->totalWeight > MAX_WEIGHT) {
        printf("Excess baggage weight for passenger %s.\n", passenger->name);
    }
}

void handleBaggage(Passenger *passenger) {
    calculateTotalWeight(passenger);
    checkBaggageWeight(passenger);
}

int main() {
    int i = 0;
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].numBags = rand() % MAX_BAGS;
        passengers[i].totalWeight = 0;
    }

    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].weight = rand() % MAX_WEIGHT;
    }

    for (i = 0; i < MAX_PASSENGERS; i++) {
        handleBaggage(&passengers[i]);
    }

    return 0;
}