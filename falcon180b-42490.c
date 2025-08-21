//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of baggage
#define MAX_BAGGAGE 100

// Define the size of each baggage
#define BAGGAGE_SIZE 10

// Define the number of baggage types
#define NUM_BAGGAGE_TYPES 3

// Define the baggage types
enum baggage_type {
    SMALL,
    MEDIUM,
    LARGE
};

// Define the structure for each baggage
typedef struct baggage {
    int id;
    enum baggage_type type;
    int destination;
} Baggage;

// Define the function to generate a random baggage ID
int generate_baggage_id() {
    return rand() % MAX_BAGGAGE;
}

// Define the function to generate a random baggage type
enum baggage_type generate_baggage_type() {
    return rand() % NUM_BAGGAGE_TYPES;
}

// Define the function to generate a random baggage destination
int generate_baggage_destination() {
    return rand() % 100;
}

// Define the function to print a baggage
void print_baggage(Baggage baggage) {
    printf("Baggage ID: %d\n", baggage.id);
    printf("Baggage Type: %d\n", baggage.type);
    printf("Baggage Destination: %d\n\n", baggage.destination);
}

// Define the function to sort the baggage by destination
void sort_baggage(Baggage baggage[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (baggage[i].destination > baggage[j].destination) {
                Baggage temp = baggage[i];
                baggage[i] = baggage[j];
                baggage[j] = temp;
            }
        }
    }
}

// Define the main function
int main() {
    // Initialize the baggage array
    Baggage baggage[MAX_BAGGAGE];

    // Generate the baggage
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        baggage[i].id = generate_baggage_id();
        baggage[i].type = generate_baggage_type();
        baggage[i].destination = generate_baggage_destination();
    }

    // Print the unsorted baggage
    printf("Unsorted Baggage:\n");
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        print_baggage(baggage[i]);
    }

    // Sort the baggage by destination
    sort_baggage(baggage, MAX_BAGGAGE);

    // Print the sorted baggage
    printf("\nSorted Baggage:\n");
    for (int i = 0; i < MAX_BAGGAGE; i++) {
        print_baggage(baggage[i]);
    }

    return 0;
}