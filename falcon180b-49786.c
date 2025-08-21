//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_WEIGHT 50

// Define the structure for each bag
typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

// Function to initialize the bags
void initializeBags(Bag *bags) {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % MAX_WEIGHT + 1;
        bags[i].destination = rand() % 10 + 1;
    }
}

// Function to sort the bags by weight in ascending order
void sortBags(Bag *bags) {
    for (int i = 0; i < MAX_BAGS - 1; i++) {
        for (int j = i + 1; j < MAX_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Function to print the bags
void printBags(Bag *bags) {
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Weight = %d kg, Destination = %d\n", bags[i].id, bags[i].weight, bags[i].destination);
    }
}

// Function to simulate the baggage handling process
void baggageHandling(Bag *bags) {
    printf("Baggage handling process started...\n");
    sortBags(bags);
    printf("Bags sorted by weight in ascending order:\n");
    printBags(bags);
    printf("\n");

    // Simulate loading the bags onto the plane
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Loading Bag %d onto the plane...\n", bags[i].id);
    }

    // Simulate unloading the bags at the destination airport
    printf("\nArrived at the destination airport.\n");
    for (int i = MAX_BAGS - 1; i >= 0; i--) {
        printf("Unloading Bag %d from the plane...\n", bags[i].id);
    }
}

int main() {
    srand(time(NULL));

    // Initialize the bags
    Bag bags[MAX_BAGS];
    initializeBags(bags);

    // Print the initial state of the bags
    printf("Initial state of the bags:\n");
    printBags(bags);

    // Simulate the baggage handling process
    baggageHandling(bags);

    return 0;
}