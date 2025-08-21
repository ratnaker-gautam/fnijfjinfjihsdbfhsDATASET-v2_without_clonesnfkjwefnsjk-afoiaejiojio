//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of bags that can be handled
#define MAX_BAGS 100

// Structure to represent a baggage
typedef struct {
    int bag_id;
    int destination;
} Baggage;

// Function to generate a random bag id
int generate_bag_id() {
    return rand() % MAX_BAGS;
}

// Function to generate a random destination
int generate_destination() {
    return rand() % 10;
}

// Function to print the details of a baggage
void print_baggage(Baggage bag) {
    printf("Baggage ID: %d, Destination: %d\n", bag.bag_id, bag.destination);
}

// Function to simulate baggage handling
void baggage_handling_simulation() {
    Baggage bags[MAX_BAGS];
    int num_bags = 0;

    // Initialize random seed
    srand(time(NULL));

    // Generate random bags
    for (int i = 0; i < MAX_BAGS; i++) {
        Baggage bag = { generate_bag_id(), generate_destination() };
        bags[i] = bag;
        num_bags++;
    }

    // Print initial state
    printf("Initial State:\n");
    for (int i = 0; i < num_bags; i++) {
        print_baggage(bags[i]);
    }

    // Simulate baggage handling
    for (int i = 0; i < num_bags; i++) {
        int bag_id = bags[i].bag_id;
        int destination = bags[i].destination;

        // Move the bag to its destination
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[j].destination == destination) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
                break;
            }
        }

        // Print updated state
        printf("Updated State:\n");
        for (int j = 0; j < num_bags; j++) {
            print_baggage(bags[j]);
        }
    }
}

int main() {
    baggage_handling_simulation();
    return 0;
}