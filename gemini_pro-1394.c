//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_VEHICLES 100
#define MAX_LANES 4
#define MAX_SPEED 100

typedef struct {
    int id;
    int lane;
    int speed;
    int distance;
} vehicle;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create a list of vehicles
    vehicle vehicles[MAX_VEHICLES];

    // Initialize the vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].lane = rand() % MAX_LANES;
        vehicles[i].speed = rand() % MAX_SPEED;
        vehicles[i].distance = 0;
    }

    // Main simulation loop
    while (1) {
        // Update the vehicles' positions
        for (int i = 0; i < MAX_VEHICLES; i++) {
            vehicles[i].distance += vehicles[i].speed;

            // Check if the vehicle has reached the end of the road
            if (vehicles[i].distance > 1000) {
                vehicles[i].distance = 0;
            }

            // Check if the vehicle is too close to the vehicle in front of it
            for (int j = i + 1; j < MAX_VEHICLES; j++) {
                if (vehicles[i].lane == vehicles[j].lane && vehicles[i].distance - vehicles[j].distance < 50) {
                    // Slow down the vehicle
                    vehicles[i].speed -= 1;
                }
            }
        }

        // Print the traffic flow
        printf("\n");
        for (int i = 0; i < MAX_LANES; i++) {
            for (int j = 0; j < MAX_VEHICLES; j++) {
                if (vehicles[j].lane == i) {
                    printf("V");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }

        // Sleep for a short period of time
        usleep(100000);
    }

    return 0;
}