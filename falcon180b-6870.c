//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled
#define MAX_BAGS 1000

// Define the structure for a bag
typedef struct {
    int id; // Bag ID
    int destination; // Bag destination
} Bag;

// Function to generate a random bag ID
int generateBagID() {
    return rand() % MAX_BAGS;
}

// Function to generate a random bag destination
int generateBagDestination() {
    return rand() % 10; // There are 10 possible destinations
}

// Function to print a bag
void printBag(Bag bag) {
    printf("Bag ID: %d, Destination: %d\n", bag.id, bag.destination);
}

// Function to simulate the baggage handling process
void baggageHandling() {
    // Initialize the array of bags
    Bag bags[MAX_BAGS];

    // Generate random bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = generateBagID();
        bags[i].destination = generateBagDestination();
    }

    // Print the initial state of the bags
    printf("Initial state of the bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printBag(bags[i]);
    }

    // Shuffle the bags
    for (int i = 0; i < MAX_BAGS; i++) {
        int j = rand() % MAX_BAGS;
        Bag temp = bags[i];
        bags[i] = bags[j];
        bags[j] = temp;
    }

    // Print the shuffled state of the bags
    printf("\nShuffled state of the bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printBag(bags[i]);
    }

    // Sort the bags by destination
    for (int i = 0; i < MAX_BAGS - 1; i++) {
        for (int j = i + 1; j < MAX_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }

    // Print the sorted state of the bags
    printf("\nSorted state of the bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printBag(bags[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    baggageHandling();

    return 0;
}