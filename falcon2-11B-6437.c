//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Define the structure to hold elevator information
typedef struct {
    int floor;
    int passengers;
    int direction;
} Elevator;

// Define the maximum number of elevators and floors
#define MAX_ELEVATORS 5
#define MAX_FLOORS 10

int main() {
    // Create an array of elevators
    Elevator elevators[MAX_ELEVATORS];
    
    // Create an array of floors
    int floors[MAX_FLOORS];
    
    // Initialize floors
    for (int i = 0; i < MAX_FLOORS; i++) {
        floors[i] = i;
    }
    
    // Initialize elevators
    for (int i = 0; i < MAX_ELEVATORS; i++) {
        elevators[i].floor = 0;
        elevators[i].passengers = 0;
        elevators[i].direction = 0;
    }
    
    // Start the simulation
    int current_floor = 1;
    int current_time = 0;
    while (current_floor <= MAX_FLOORS) {
        // Check each elevator
        for (int i = 0; i < MAX_ELEVATORS; i++) {
            if (elevators[i].floor == current_floor) {
                // Move the elevator
                if (elevators[i].direction == 0) {
                    elevators[i].floor++;
                } else {
                    elevators[i].floor--;
                }
                elevators[i].direction =!elevators[i].direction;
                
                // Check if there are passengers waiting
                if (elevators[i].floor == 0) {
                    int passengers_waiting = elevators[i].passengers;
                    if (passengers_waiting > 0) {
                        // Wait for the elevator
                        while (passengers_waiting > 0) {
                            current_time++;
                            passengers_waiting--;
                        }
                    }
                }
                
                // Check if there are passengers waiting
                if (elevators[i].floor == MAX_FLOORS) {
                    int passengers_waiting = elevators[i].passengers;
                    if (passengers_waiting > 0) {
                        // Wait for the elevator
                        while (passengers_waiting > 0) {
                            current_time++;
                            passengers_waiting--;
                        }
                    }
                }
            }
        }
        
        // Print the current floor
        printf("%d\n", current_floor);
        
        // Print the current time
        printf("%d\n", current_time);
        
        // Update the current floor
        current_floor++;
    }
    
    return 0;
}