//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags that can be handled by the airport
#define NUM_BAGS 100
// Define the maximum weight limit for a bag
#define MAX_WEIGHT 50
// Define the maximum number of bags that can be handled per minute
#define MAX_BAGS_PER_MINUTE 10
// Define the maximum number of minutes the airport can operate
#define MAX_OPERATING_MINUTES 60

struct Bag {
    int weight;
    int destination;
};

// Function to generate a random weight for a bag
int generateRandomWeight() {
    return rand() % MAX_WEIGHT + 1;
}

// Function to generate a random destination for a bag
int generateRandomDestination() {
    return rand() % 10 + 1;
}

// Function to print a bag's details
void printBagDetails(struct Bag bag) {
    printf("Bag weight: %d\n", bag.weight);
    printf("Bag destination: %d\n", bag.destination);
}

// Function to handle a bag at the airport
void handleBag(struct Bag bag) {
    int weightLimit = generateRandomWeight();
    if (bag.weight > weightLimit) {
        printf("Bag %d is overweight and cannot be handled.\n", bag.destination);
    } else {
        printf("Bag %d has been handled successfully.\n", bag.destination);
    }
}

int main() {
    srand(time(NULL));

    // Create an array of bags
    struct Bag bags[NUM_BAGS];

    // Generate random weights and destinations for the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].weight = generateRandomWeight();
        bags[i].destination = generateRandomDestination();
    }

    // Handle the bags at the airport
    int bagsHandled = 0;
    int minutesElapsed = 0;
    while (bagsHandled < NUM_BAGS && minutesElapsed < MAX_OPERATING_MINUTES) {
        for (int i = 0; i < MAX_BAGS_PER_MINUTE && bagsHandled < NUM_BAGS; i++) {
            handleBag(bags[bagsHandled]);
            bagsHandled++;
        }
        minutesElapsed++;
    }

    // Print the total number of bags handled
    printf("Total bags handled: %d\n", bagsHandled);

    return 0;
}