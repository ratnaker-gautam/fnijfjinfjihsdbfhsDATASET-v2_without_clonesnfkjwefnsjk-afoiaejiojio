//Code Llama-13B DATASET v1.0 Category: Traffic Light Controller ; Style: Claude Shannon
// Traffic Light Controller

#include <stdio.h>

int main() {
    // Define constants
    const int MAX_CARS = 5;
    const int TIME_RED = 5;
    const int TIME_GREEN = 3;
    const int TIME_YELLOW = 2;

    // Define variables
    int cars[MAX_CARS];
    int cars_arrived = 0;
    int cars_departed = 0;
    int current_time = 0;
    int cycle_time = 0;

    // Initialize cars
    for (int i = 0; i < MAX_CARS; i++) {
        cars[i] = 0;
    }

    // Main loop
    while (1) {
        // Check for cars arriving
        if (cars_arrived < MAX_CARS && current_time % TIME_YELLOW == 0) {
            cars[cars_arrived] = 1;
            cars_arrived++;
        }

        // Check for cars departing
        if (cars_departed < cars_arrived && current_time % TIME_GREEN == 0) {
            cars[cars_departed] = 0;
            cars_departed++;
        }

        // Check for cycle end
        if (cars_departed == cars_arrived) {
            cars_arrived = 0;
            cars_departed = 0;
            cycle_time = 0;
        }

        // Print current state
        if (current_time % TIME_YELLOW == 0) {
            printf("Cycle time: %d\n", cycle_time);
            printf("Cars arrived: %d\n", cars_arrived);
            printf("Cars departed: %d\n", cars_departed);
            printf("Cars remaining: %d\n", cars_arrived - cars_departed);
        }

        // Increment time
        current_time++;
        cycle_time++;
    }

    return 0;
}