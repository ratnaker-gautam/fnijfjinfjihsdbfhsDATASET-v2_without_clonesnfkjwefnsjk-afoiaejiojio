//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_TYPES 5
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 20

// Baggage data structure
typedef struct {
    int id;
    int type;
    int destination;
} Bag;

// Function to initialize baggage data
void initializeBags(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].type = rand() % BAG_TYPES + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

// Function to print baggage data
void printBags(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Type %d, Destination %d\n", bags[i].id, bags[i].type, bags[i].destination);
    }
}

// Function to sort baggage by destination
void sortBags(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int j = i;
        while (j > 0 && bags[j].destination < bags[j - 1].destination) {
            Bag temp = bags[j];
            bags[j] = bags[j - 1];
            bags[j - 1] = temp;
            j--;
        }
    }
}

// Function to simulate baggage handling
void baggageHandling(Bag *bags) {
    sortBags(bags);
    int numBagsPerDestination[NUM_DESTINATIONS] = {0};
    for (int i = 0; i < NUM_BAGS; i++) {
        numBagsPerDestination[bags[i].destination - 1]++;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        if (numBagsPerDestination[i] > MAX_BAGS_PER_DESTINATION) {
            printf("Overload at destination %d: %d bags\n", i + 1, numBagsPerDestination[i]);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initializeBags(bags);
    printf("Initial baggage data:\n");
    printBags(bags);
    baggageHandling(bags);
    return 0;
}