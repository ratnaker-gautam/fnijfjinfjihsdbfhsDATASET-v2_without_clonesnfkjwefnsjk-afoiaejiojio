//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WEIGHT 50

// Define the structure of each bag
typedef struct {
    char destination[10];
    int weight;
} Bag;

// Function to generate a random destination
char* generate_destination() {
    char* destinations[] = {"New York", "Los Angeles", "Chicago", "Houston", "Philadelphia", "Phoenix", "San Antonio", "San Diego", "Dallas", "San Jose"};
    return destinations[rand() % 10];
}

// Function to generate a random weight between 1 and MAX_WEIGHT
int generate_weight() {
    return rand() % MAX_WEIGHT + 1;
}

// Function to print the details of each bag
void print_bag(Bag bag) {
    printf("Destination: %s, Weight: %d kg\n", bag.destination, bag.weight);
}

// Function to simulate the baggage handling process
void baggage_handling(Bag bags[], int num_bags) {
    // Initialize the time seed
    srand(time(NULL));

    // Print the initial state of the baggage
    printf("Initial State:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }

    // Simulate the baggage handling process
    for (int i = 0; i < num_bags; i++) {
        int weight = generate_weight();
        if (weight <= MAX_WEIGHT) {
            strcpy(bags[i].destination, generate_destination());
            bags[i].weight = weight;
            printf("Bag %d processed successfully, new destination: %s, weight: %d kg\n", i + 1, bags[i].destination, bags[i].weight);
        } else {
            printf("Bag %d overweight, weight: %d kg\n", i + 1, weight);
        }
    }

    // Print the final state of the baggage
    printf("\nFinal State:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
}

int main() {
    // Initialize the baggage array
    Bag bags[NUM_BAGS];

    // Populate the baggage array with random data
    for (int i = 0; i < NUM_BAGS; i++) {
        strcpy(bags[i].destination, "");
        bags[i].weight = 0;
    }

    // Simulate the baggage handling process
    baggage_handling(bags, NUM_BAGS);

    return 0;
}