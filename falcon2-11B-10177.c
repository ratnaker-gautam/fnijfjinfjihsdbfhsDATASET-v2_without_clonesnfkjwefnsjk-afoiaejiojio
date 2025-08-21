//Falcon2-11B DATASET v1.0 Category: Traffic Flow Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create a struct to represent a vehicle
    struct vehicle {
        int id;
        int speed;
        int lane;
    };

    // Create an array to store vehicles
    struct vehicle vehicles[100];

    // Seed the random number generator
    srand(time(NULL));

    // Loop through each vehicle in the array
    for (int i = 0; i < 100; i++) {
        // Generate a random speed for the vehicle
        vehicles[i].speed = rand() % 20 + 1;

        // Generate a random lane for the vehicle
        vehicles[i].lane = rand() % 3 + 1;

        // Print out the vehicle information
        printf("Vehicle %d is in lane %d at a speed of %d.\n",
               vehicles[i].id, vehicles[i].lane, vehicles[i].speed);
    }

    // Sort the vehicles by lane
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100 - i - 1; j++) {
            if (vehicles[j].lane > vehicles[j + 1].lane) {
                struct vehicle temp = vehicles[j];
                vehicles[j] = vehicles[j + 1];
                vehicles[j + 1] = temp;
            }
        }
    }

    // Print out the sorted vehicles
    for (int i = 0; i < 100; i++) {
        printf("Vehicle %d is in lane %d at a speed of %d.\n",
               vehicles[i].id, vehicles[i].lane, vehicles[i].speed);
    }

    return 0;
}