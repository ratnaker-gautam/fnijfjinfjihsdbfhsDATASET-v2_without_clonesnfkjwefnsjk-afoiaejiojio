//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Traffic simulation parameters
#define NUM_LANES 4
#define NUM_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 5
#define PROB_CHANGE_LANE 0.1
#define PROB_SLOW_DOWN 0.05
#define PROB_SPEED_UP 0.05

// Vehicle data structure
typedef struct {
    int lane;
    int speed;
} Vehicle;

// Function to initialize the traffic simulation
void init_traffic(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED) + MIN_SPEED;
    }
}

// Function to update the traffic simulation
void update_traffic(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        // Check if the vehicle should change lane
        if (rand() < PROB_CHANGE_LANE) {
            // Choose a random lane to change to
            int new_lane = rand() % NUM_LANES;

            // Check if the new lane is clear
            if (vehicles[i].lane != new_lane && vehicles[i].speed > 0) {
                vehicles[i].lane = new_lane;
            }
        }

        // Check if the vehicle should slow down
        if (rand() < PROB_SLOW_DOWN) {
            vehicles[i].speed--;
        }

        // Check if the vehicle should speed up
        if (rand() < PROB_SPEED_UP) {
            vehicles[i].speed++;
        }

        // Make sure the vehicle's speed is within the allowed range
        vehicles[i].speed = fmin(fmax(vehicles[i].speed, MIN_SPEED), MAX_SPEED);
    }
}

// Function to print the traffic simulation
void print_traffic(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_LANES; i++) {
        for (int j = 0; j < NUM_VEHICLES; j++) {
            if (vehicles[j].lane == i) {
                printf("%d ", vehicles[j].speed);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Vehicle vehicles[NUM_VEHICLES];
    init_traffic(vehicles);

    for (int i = 0; i < 1000; i++) {
        update_traffic(vehicles);
        print_traffic(vehicles);
        printf("\n");
    }

    return 0;
}