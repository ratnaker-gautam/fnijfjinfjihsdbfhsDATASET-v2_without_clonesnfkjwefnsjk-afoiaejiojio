//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

int main() {

    // Define traffic light status
    int trafficLightStatus = 0; // 0 - red, 1 - yellow, 2 - green

    // Define number of vehicles
    int numVehicles = 0;

    // Create a loop to simulate traffic flow
    while (1) {

        // Check if the traffic light is red
        if (trafficLightStatus == 0) {

            // Increment the number of vehicles
            numVehicles++;

            // Simulate vehicle movement
            for (int i = 0; i < numVehicles; i++) {
                printf("Vehicle %d is moving forward.\n", i);
            }

            // Wait for the traffic light to change
            printf("Traffic light is red. Please wait...\n");
            sleep(2);

        }

        // Check if the traffic light is yellow
        else if (trafficLightStatus == 1) {

            // Simulate vehicle movement
            for (int i = 0; i < numVehicles; i++) {
                printf("Vehicle %d is changing lanes.\n", i);
            }

            // Wait for the traffic light to change
            printf("Traffic light is yellow. Please wait...\n");
            sleep(2);

        }

        // Check if the traffic light is green
        else if (trafficLightStatus == 2) {

            // Simulate vehicle movement
            for (int i = 0; i < numVehicles; i++) {
                printf("Vehicle %d is moving back.\n", i);
            }

            // Reset the number of vehicles
            numVehicles = 0;

            // Wait for the traffic light to change
            printf("Traffic light is green. Please wait...\n");
            sleep(2);
        }

        // Increment the traffic light status
        trafficLightStatus++;

        // If the traffic light status reaches the end, start over
        if (trafficLightStatus == 3) {
            trafficLightStatus = 0;
        }
    }

    return 0;
}