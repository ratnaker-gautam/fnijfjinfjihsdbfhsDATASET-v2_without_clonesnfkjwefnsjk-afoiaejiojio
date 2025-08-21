//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000

// Define the baggage structure
struct baggage {
    int id;
    char destination;
    int weight;
};

// Function to generate a random baggage ID
int generate_baggage_id() {
    return rand() % MAX_BAGS;
}

// Function to generate a random destination
char generate_destination() {
    int rand_num = rand() % 26;
    if (rand_num < 10) {
        return rand_num + 'A';
    } else {
        return rand_num + 'a';
    }
}

// Function to generate a random weight
int generate_weight() {
    return rand() % 50 + 1;
}

// Function to print a baggage
void print_baggage(struct baggage bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %c\n", bag.destination);
    printf("Weight: %d kg\n", bag.weight);
}

// Function to simulate the baggage handling process
void simulate_baggage_handling() {
    // Initialize the baggage array
    struct baggage baggage[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        baggage[i].id = generate_baggage_id();
        baggage[i].destination = generate_destination();
        baggage[i].weight = generate_weight();
    }

    // Print the baggage before handling
    printf("Baggage before handling:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        print_baggage(baggage[i]);
    }

    // Shuffle the baggage array
    for (int i = 0; i < MAX_BAGS; i++) {
        int rand_index = rand() % MAX_BAGS;
        struct baggage temp = baggage[i];
        baggage[i] = baggage[rand_index];
        baggage[rand_index] = temp;
    }

    // Print the baggage after handling
    printf("\nBaggage after handling:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        print_baggage(baggage[i]);
    }
}

// Main function
int main() {
    srand(time(NULL)); // Initialize the random seed
    simulate_baggage_handling();
    return 0;
}