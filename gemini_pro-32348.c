//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of bags and the maximum weight of each bag
#define NUM_BAGS 100
#define MAX_WEIGHT 50

// Create a struct to represent a bag
typedef struct {
    int weight;
    int destination;
} bag;

// Create a function to generate a random bag
bag generate_bag() {
    bag b;
    b.weight = rand() % MAX_WEIGHT + 1;
    b.destination = rand() % 10 + 1;
    return b;
}

// Create a function to simulate the baggage handling system
void simulate_baggage_handling(bag *bags) {
    // Loop through each bag
    for (int i = 0; i < NUM_BAGS; i++) {
        // Check if the bag is overweight
        if (bags[i].weight > MAX_WEIGHT) {
            // Send the bag to the oversized baggage area
            printf("Bag %d is overweight and has been sent to the oversized baggage area.\n", i);
        } else {
            // Send the bag to the correct destination
            printf("Bag %d has been sent to destination %d.\n", i, bags[i].destination);
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of bags
    bag bags[NUM_BAGS];

    // Generate the bags
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i] = generate_bag();
    }

    // Simulate the baggage handling system
    simulate_baggage_handling(bags);

    return 0;
}