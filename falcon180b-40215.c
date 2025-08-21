//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

// Struct for a single bag
typedef struct {
    int id;
    int destination;
} Bag;

// Function to print the status of the baggage handling system
void print_status(Bag bags[], int num_bags) {
    printf("\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d is destined for location %d\n", bags[i].id, bags[i].destination);
    }
}

// Function to simulate the baggage handling process
void baggage_handling(Bag bags[], int num_bags) {
    // Initialize random seed
    srand(time(0));

    // Shuffle the bags
    for (int i = 0; i < num_bags; i++) {
        int j = rand() % num_bags;
        Bag temp = bags[i];
        bags[i] = bags[j];
        bags[j] = temp;
    }

    // Sort the bags by destination
    for (int i = 0; i < num_bags; i++) {
        int j;
        for (j = i + 1; j < num_bags; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }

    // Print the status of the baggage handling system
    print_status(bags, num_bags);
}

int main() {
    // Initialize bags
    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }

    // Simulate baggage handling process
    baggage_handling(bags, NUM_BAGS);

    return 0;
}