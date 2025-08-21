//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50

// Define the structure of a bag
typedef struct {
    int destination;
    int weight;
    int status;
} Bag;

// Function prototypes
void generateBags(Bag bags[]);
void sortBags(Bag bags[], int numBags);
void printBags(Bag bags[], int numBags);
void distributeBags(Bag bags[], int numBags);

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create an array of bags
    Bag bags[NUM_BAGS];

    // Generate random bags
    generateBags(bags);

    // Sort bags by destination
    sortBags(bags, NUM_BAGS);

    // Print sorted bags
    printf("Sorted bags by destination:\n");
    printBags(bags, NUM_BAGS);

    // Distribute bags to their destinations
    distributeBags(bags, NUM_BAGS);

    return 0;
}

// Function to generate random bags with random destinations and weights
void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_SIZE + 1; // Bags have a minimum weight of 1 kg
        bags[i].status = 0; // Mark as unsorted
    }
}

// Function to sort bags by destination
void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination > bags[j].destination) {
                // Swap bags if the destination of the current bag is greater than the next bag
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Function to print bags
void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d: Destination = %d, Weight = %d kg\n", i, bags[i].destination, bags[i].weight);
    }
}

// Function to distribute bags to their destinations
void distributeBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        if (bags[i].status == 0) {
            // Bag is unsorted, distribute to its destination
            int destination = bags[i].destination;
            printf("Distributing bag %d to destination %d\n", i, destination);
            bags[i].status = 1; // Mark as sorted
        }
    }
}