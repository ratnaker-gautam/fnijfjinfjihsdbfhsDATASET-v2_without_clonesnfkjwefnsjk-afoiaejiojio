//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

// Passenger and baggage types
typedef enum { ECONOMY, BUSINESS, FIRST_CLASS } passenger_class;
typedef enum { SMALL, MEDIUM, LARGE } baggage_size;

// Baggage handling system
typedef struct {
    int num_check_in_desks;
    int num_security_lines;
    int num_baggage_carousels;
} baggage_handling_system;

// Passenger
typedef struct {
    passenger_class class;
    baggage_size baggage_size;
    int arrival_time;
} passenger;

// Baggage
typedef struct {
    int passenger_id;
    baggage_size size;
    int check_in_time;
    int security_time;
    int carousel_time;
} baggage;

// Baggage handling simulation
void baggage_handling_simulation(baggage_handling_system system, passenger* passengers, int num_passengers) {
    // Initialize baggage handling system
    int check_in_desks[system.num_check_in_desks];
    int security_lines[system.num_security_lines];
    int baggage_carousels[system.num_baggage_carousels];
    for (int i = 0; i < system.num_check_in_desks; i++) check_in_desks[i] = -1;
    for (int i = 0; i < system.num_security_lines; i++) security_lines[i] = -1;
    for (int i = 0; i < system.num_baggage_carousels; i++) baggage_carousels[i] = -1;

    // Initialize baggage
    baggage* bags = malloc(num_passengers * sizeof(baggage));
    for (int i = 0; i < num_passengers; i++) {
        bags[i].passenger_id = passengers[i].class;
        bags[i].size = passengers[i].baggage_size;
        bags[i].check_in_time = -1;
        bags[i].security_time = -1;
        bags[i].carousel_time = -1;
    }

    // Simulation loop
    int current_time = 0;
    int num_checked_in = 0;
    int num_secured = 0;
    int num_claimed = 0;
    while (num_claimed < num_passengers) {
        // Check if any passengers are arriving
        for (int i = 0; i < num_passengers; i++) {
            if (passengers[i].arrival_time == current_time) {
                // Find an available check-in desk for the passenger
                for (int j = 0; j < system.num_check_in_desks; j++) {
                    if (check_in_desks[j] == -1) {
                        check_in_desks[j] = i;
                        bags[i].check_in_time = current_time;
                        num_checked_in++;
                        break;
                    }
                }
            }
        }

        // Check if any bags are ready for security
        for (int i = 0; i < num_passengers; i++) {
            if (bags[i].check_in_time != -1 && bags[i].security_time == -1) {
                // Find an available security line for the bag
                for (int j = 0; j < system.num_security_lines; j++) {
                    if (security_lines[j] == -1) {
                        security_lines[j] = i;
                        bags[i].security_time = current_time;
                        num_secured++;
                        break;
                    }
                }
            }
        }

        // Check if any bags are ready for the carousel
        for (int i = 0; i < num_passengers; i++) {
            if (bags[i].security_time != -1 && bags[i].carousel_time == -1) {
                // Find an available baggage carousel for the bag
                for (int j = 0; j < system.num_baggage_carousels; j++) {
                    if (baggage_carousels[j] == -1) {
                        baggage_carousels[j] = i;
                        bags[i].carousel_time = current_time;
                        num_claimed++;
                        break;
                    }
                }
            }
        }

        // Print the status of the baggage handling system
        printf("Time: %d\n", current_time);
        printf("Checked in: %d\n", num_checked_in);
        printf("Secured: %d\n", num_secured);
        printf("Claimed: %d\n", num_claimed);
        printf("\n");

        // Increment the current time
        current_time++;
        
        // Sleep for a second
        sleep(1);
    }

    // Clean up
    free(bags);
}

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Define baggage handling system
    baggage_handling_system system = {
        .num_check_in_desks = 10,
        .num_security_lines = 5,
        .num_baggage_carousels = 3
    };

    // Define passengers
    int num_passengers = 100;
    passenger passengers[num_passengers];
    for (int i = 0; i < num_passengers; i++) {
        passengers[i].class = rand() % 3;
        passengers[i].baggage_size = rand() % 3;
        passengers[i].arrival_time = rand() % 100;
    }

    // Run baggage handling simulation
    baggage_handling_simulation(system, passengers, num_passengers);

    return 0;
}