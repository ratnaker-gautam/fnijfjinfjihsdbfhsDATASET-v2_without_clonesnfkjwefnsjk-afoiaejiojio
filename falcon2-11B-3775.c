//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int numCars = 100; // number of cars to simulate
    int numCycles = 10; // number of traffic light cycles to simulate
    int i;

    // Initialize variables
    int carsAtTrafficLight = 0; // number of cars waiting at traffic light
    int carsInStreet = 0; // number of cars currently in the street

    // Loop for each traffic light cycle
    for (i = 0; i < numCycles; i++) {
        // Print current cycle number
        printf("Cycle %d:\n", i + 1);

        // Wait for the next cycle to start
        sleep(10); // wait for 10 seconds

        // Reset variables for the next cycle
        carsAtTrafficLight = 0;
        carsInStreet = 0;

        // Generate random arrival times for each car
        for (i = 0; i < numCars; i++) {
            int arrivalTime = rand() % 300; // arrival time between 0 and 300 seconds
            int crossingTime = rand() % 10; // crossing time between 0 and 10 seconds

            // Wait for the car to arrive
            sleep(arrivalTime);

            // Add the car to the street
            carsInStreet++;

            // Wait for the car to cross the street
            sleep(crossingTime);

            // Remove the car from the street
            carsInStreet--;
        }

        // Print number of cars in the street at the end of the cycle
        printf("Cars in the street: %d\n", carsInStreet);

        // Print number of cars at the traffic light at the end of the cycle
        printf("Cars at traffic light: %d\n", carsAtTrafficLight);

        // Print the color of the traffic light
        if (i % 3 == 0) {
            printf("Traffic light is green\n");
        } else if (i % 3 == 1) {
            printf("Traffic light is yellow\n");
        } else {
            printf("Traffic light is red\n");
        }

        // Print a newline to start the next line of output
        printf("\n");
    }

    return 0;
}