//Falcon2-11B DATASET v1.0 Category: Elevator Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the elevator status
    int elevator_floor = 1;
    int elevator_direction = 1; // 1 = up, -1 = down
    
    // Initialize the floors
    int floors[20] = {0}; // 20 floors
    
    // Initialize the passengers
    int passengers[10] = {0}; // 10 passengers
    
    // Randomize the initial floors and passengers
    for (int i = 0; i < 20; i++) {
        floors[i] = rand() % 10 + 1;
    }
    for (int i = 0; i < 10; i++) {
        passengers[i] = rand() % 5 + 1;
    }
    
    // Loop forever
    while (1) {
        // Wait for a passenger to arrive
        if (passengers[elevator_floor] == 0) {
            int next_floor = -1;
            
            // Check if the elevator is moving up or down
            if (elevator_direction > 0) {
                next_floor = (elevator_floor + 1) % 20;
            } else {
                next_floor = (elevator_floor - 1 + 20) % 20;
            }
            
            // Check if the elevator can go to the next floor
            if (next_floor == floors[elevator_floor]) {
                next_floor = -1;
            } else {
                next_floor++;
            }
            
            // Move the elevator to the next floor
            elevator_floor = next_floor;
            elevator_direction = (next_floor - elevator_floor) / abs(next_floor - elevator_floor);
        }
        
        // Check if a passenger wants to enter the elevator
        if (passengers[elevator_floor] > 0) {
            passengers[elevator_floor]--;
            
            // Check if the elevator is moving up or down
            if (elevator_direction > 0) {
                elevator_floor = (elevator_floor + 1) % 20;
            } else {
                elevator_floor = (elevator_floor - 1 + 20) % 20;
            }
        }
        
        // Check if a passenger wants to exit the elevator
        if (passengers[elevator_floor] < 10) {
            passengers[elevator_floor]++;
            
            // Check if the elevator is moving up or down
            if (elevator_direction > 0) {
                elevator_floor = (elevator_floor + 1) % 20;
            } else {
                elevator_floor = (elevator_floor - 1 + 20) % 20;
            }
        }
        
        // Print the current state of the elevator
        printf("Elevator status: %d (%d)\n", elevator_floor, elevator_direction);
        printf("Passengers: ");
        for (int i = 0; i < 10; i++) {
            printf("%d ", passengers[i]);
        }
        printf("\n");
    }
    
    return 0;
}