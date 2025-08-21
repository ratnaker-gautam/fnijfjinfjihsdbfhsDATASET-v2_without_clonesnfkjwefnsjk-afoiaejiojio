//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of bags that can be handled
#define MAX_BAGS 100

// Define the struct for a single bag
typedef struct {
    int id; // Unique identifier for the bag
    int destination; // Final destination of the bag
    int status; // Status of the bag (0 = not handled, 1 = handled)
} Bag;

// Function to initialize the bags
void initBags(Bag* bags) {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1; // Assign a unique identifier to each bag
        bags[i].destination = rand() % 10 + 1; // Assign a random destination to each bag
        bags[i].status = 0; // Mark the bag as not handled
    }
}

// Function to display the current status of the bags
void displayBags(Bag* bags) {
    printf("Current status of the bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        if (bags[i].status == 0) {
            printf("Bag %d: Not handled\n", bags[i].id);
        } else {
            printf("Bag %d: Handled, destination: %d\n", bags[i].id, bags[i].destination);
        }
    }
}

// Function to handle a bag
void handleBag(Bag* bags, int bagId) {
    for (int i = 0; i < MAX_BAGS; i++) {
        if (bags[i].id == bagId) {
            bags[i].status = 1; // Mark the bag as handled
            printf("Bag %d has been handled.\n", bagId);
            break;
        }
    }
}

int main() {
    Bag bags[MAX_BAGS]; // Array to store the bags

    // Initialize the bags
    initBags(bags);

    // Display the current status of the bags
    displayBags(bags);

    // Handle a random bag
    int randomBagId = rand() % MAX_BAGS;
    handleBag(bags, randomBagId);

    // Display the current status of the bags again
    displayBags(bags);

    return 0;
}