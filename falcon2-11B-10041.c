//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

// Function to simulate traffic flow
void traffic_flow_simulation(int road_length) {
    // Variables to represent the road and cars
    int cars[road_length];
    int num_cars = 0;
    
    // Loop to simulate time
    int time = 0;
    while (time < 100) {
        // Check if there are cars on the road
        if (num_cars > 0) {
            // Simulate movement of cars
            for (int i = 0; i < num_cars; i++) {
                if (cars[i] == road_length - 1) {
                    // Remove car from list
                    num_cars--;
                    printf("Car %d left the road.\n", i + 1);
                } else {
                    // Shift car to next position
                    cars[i]++;
                }
            }
        }
        
        // Add new cars if none are on the road
        if (num_cars == 0) {
            int num_new_cars = rand() % 3;
            for (int j = 0; j < num_new_cars; j++) {
                cars[num_cars] = 0;
                num_cars++;
            }
        }
        
        // Increment time
        time++;
    }
    
    // Return 0 to indicate successful execution
    return 0;
}

int main() {
    // Call traffic flow simulation function
    traffic_flow_simulation(10);
    
    return 0;
}