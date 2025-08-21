//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Constants
#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_CARROUSELS 5

// Data structures
typedef struct {
    int id;
    int flight_id;
    int carousel_id;
    bool arrived;
} Bag;

typedef struct {
    int id;
    int num_bags;
    Bag bags[MAX_BAGS];
} Flight;

typedef struct {
    int id;
    int capacity;
    int num_bags;
    Bag bags[MAX_BAGS];
} Carousel;

// Global variables
Flight flights[MAX_FLIGHTS];
Carousel carousels[MAX_CARROUSELS];

// Function declarations
void initialize_simulation();
void simulate_arrivals();
void simulate_departures();
void print_results();

// Main function
int main() {
    // Initialize the simulation
    initialize_simulation();

    // Simulate arrivals and departures
    simulate_arrivals();
    simulate_departures();

    // Print the results
    print_results();

    return 0;
}

// Function definitions
void initialize_simulation() {
    // Set the random seed
    srand(time(NULL));

    // Initialize the flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i;
        flights[i].num_bags = rand() % MAX_BAGS;
        for (int j = 0; j < flights[i].num_bags; j++) {
            flights[i].bags[j].id = j;
            flights[i].bags[j].flight_id = i;
            flights[i].bags[j].carousel_id = rand() % MAX_CARROUSELS;
            flights[i].bags[j].arrived = false;
        }
    }

    // Initialize the carousels
    for (int i = 0; i < MAX_CARROUSELS; i++) {
        carousels[i].id = i;
        carousels[i].capacity = 100;
        carousels[i].num_bags = 0;
    }
}

void simulate_arrivals() {
    // Loop over the flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        // Arrive at a random carousel
        int carousel_id = rand() % MAX_CARROUSELS;

        // Unload the bags
        for (int j = 0; j < flights[i].num_bags; j++) {
            // Add the bag to the carousel
            carousels[carousel_id].bags[carousels[carousel_id].num_bags++] = flights[i].bags[j];

            // Mark the bag as arrived
            flights[i].bags[j].arrived = true;
        }
    }
}

void simulate_departures() {
    // Loop over the carousels
    for (int i = 0; i < MAX_CARROUSELS; i++) {
        // Load the bags
        for (int j = 0; j < carousels[i].num_bags; j++) {
            // Find the flight for the bag
            Flight* flight = &flights[carousels[i].bags[j].flight_id];

            // Add the bag to the flight
            flight->bags[flight->num_bags++] = carousels[i].bags[j];

            // Remove the bag from the carousel
            carousels[i].bags[j--] = carousels[i].bags[--carousels[i].num_bags];
        }
    }
}

void print_results() {
    // Loop over the flights
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d:\n", flights[i].id);

        // Loop over the bags
        for (int j = 0; j < flights[i].num_bags; j++) {
            printf("  Bag %d: ", flights[i].bags[j].id);

            // Check if the bag arrived
            if (flights[i].bags[j].arrived) {
                printf("Arrived at carousel %d\n", flights[i].bags[j].carousel_id);
            } else {
                printf("Did not arrive\n");
            }
        }
    }
}