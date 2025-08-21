//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of time travelers
#define MAX_TRAVELERS 10

// Define the structure of a time traveler
typedef struct {
    int id;             // The ID of the time traveler
    int year_of_birth;  // The year of birth of the time traveler
    int year_of_travel; // The year the time traveler traveled to
} time_traveler;

// Define the structure of the time travel simulator
typedef struct {
    time_traveler travelers[MAX_TRAVELERS]; // The array of time travelers
    int num_travelers;                  // The number of time travelers
} time_travel_simulator;

// Create a new time travel simulator
time_travel_simulator* create_time_travel_simulator() {
    time_travel_simulator* simulator = (time_travel_simulator*)malloc(sizeof(time_travel_simulator));
    if (simulator == NULL) {
        return NULL;
    }
    simulator->num_travelers = 0;
    return simulator;
}

// Destroy a time travel simulator
void destroy_time_travel_simulator(time_travel_simulator* simulator) {
    free(simulator);
}

// Add a time traveler to the simulator
int add_time_traveler(time_travel_simulator* simulator, time_traveler traveler) {
    if (simulator->num_travelers >= MAX_TRAVELERS) {
        return -1;
    }
    simulator->travelers[simulator->num_travelers] = traveler;
    simulator->num_travelers++;
    return 0;
}

// Remove a time traveler from the simulator
int remove_time_traveler(time_travel_simulator* simulator, int id) {
    for (int i = 0; i < simulator->num_travelers; i++) {
        if (simulator->travelers[i].id == id) {
            for (int j = i + 1; j < simulator->num_travelers; j++) {
                simulator->travelers[j - 1] = simulator->travelers[j];
            }
            simulator->num_travelers--;
            return 0;
        }
    }
    return -1;
}

// Simulate time travel
void simulate_time_travel(time_travel_simulator* simulator) {
    for (int i = 0; i < simulator->num_travelers; i++) {
        time_traveler traveler = simulator->travelers[i];
        int year_delta = traveler.year_of_travel - traveler.year_of_birth;
        printf("Time traveler %d traveled from %d to %d, a difference of %d years.\n", traveler.id, traveler.year_of_birth, traveler.year_of_travel, year_delta);
    }
}

// Print the time travel simulator
void print_time_travel_simulator(time_travel_simulator* simulator) {
    printf("Time travel simulator:\n");
    for (int i = 0; i < simulator->num_travelers; i++) {
        time_traveler traveler = simulator->travelers[i];
        printf("Time traveler %d: year of birth = %d, year of travel = %d\n", traveler.id, traveler.year_of_birth, traveler.year_of_travel);
    }
}

// Main function
int main() {
    // Create a new time travel simulator
    time_travel_simulator* simulator = create_time_travel_simulator();
    if (simulator == NULL) {
        return -1;
    }

    // Add some time travelers to the simulator
    time_traveler traveler1 = {1, 1980, 2020};
    add_time_traveler(simulator, traveler1);
    time_traveler traveler2 = {2, 1990, 2030};
    add_time_traveler(simulator, traveler2);
    time_traveler traveler3 = {3, 2000, 2040};
    add_time_traveler(simulator, traveler3);

    // Print the time travel simulator
    print_time_travel_simulator(simulator);

    // Simulate time travel
    simulate_time_travel(simulator);

    // Destroy the time travel simulator
    destroy_time_travel_simulator(simulator);

    return 0;
}