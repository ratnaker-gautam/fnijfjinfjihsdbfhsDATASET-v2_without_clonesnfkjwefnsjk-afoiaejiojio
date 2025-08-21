//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the parameters of the simulation
#define NUM_LANES 3
#define NUM_VEHICLES 100
#define MAX_SPEED 10
#define MIN_SPEED 5

// Define the data structures for the simulation
typedef struct vehicle {
    int lane;
    int position;
    int speed;
} vehicle;

typedef struct lane {
    vehicle* vehicles;
    int num_vehicles;
} lane;

// Initialize the simulation
void init_simulation(lane* lanes, vehicle* vehicles) {
    // Initialize the lanes
    for (int i = 0; i < NUM_LANES; i++) {
        lanes[i].vehicles = malloc(sizeof(vehicle) * NUM_VEHICLES);
        lanes[i].num_vehicles = 0;
    }

    // Initialize the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].lane = rand() % NUM_LANES;
        vehicles[i].position = rand() % 100;
        vehicles[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

// Update the simulation
void update_simulation(lane* lanes, vehicle* vehicles) {
    // Update the positions of the vehicles
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].position += vehicles[i].speed;
    }

    // Check for collisions
    for (int i = 0; i < NUM_VEHICLES; i++) {
        for (int j = i + 1; j < NUM_VEHICLES; j++) {
            if (vehicles[i].lane == vehicles[j].lane && vehicles[i].position == vehicles[j].position) {
                // Collision!
                vehicles[i].speed = 0;
                vehicles[j].speed = 0;
            }
        }
    }

    // Check for lane changes
    for (int i = 0; i < NUM_VEHICLES; i++) {
        if (vehicles[i].speed < MAX_SPEED) {
            // Check if there is a slower vehicle in front of me
            for (int j = i + 1; j < NUM_VEHICLES; j++) {
                if (vehicles[j].lane == vehicles[i].lane && vehicles[j].position < vehicles[i].position) {
                    // There is a slower vehicle in front of me
                    if (rand() % 100 < 10) {
                        // Change lanes
                        vehicles[i].lane = (vehicles[i].lane + 1) % NUM_LANES;
                    }
                }
            }
        }
    }
}

// Draw the simulation
void draw_simulation(lane* lanes, vehicle* vehicles) {
    // Clear the screen
    system("clear");

    // Draw the lanes
    for (int i = 0; i < NUM_LANES; i++) {
        printf("Lane %d: ", i);
        for (int j = 0; j < lanes[i].num_vehicles; j++) {
            printf("V ");
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the simulation
    lane lanes[NUM_LANES];
    vehicle vehicles[NUM_VEHICLES];
    init_simulation(lanes, vehicles);

    // Run the simulation
    while (1) {
        // Update the simulation
        update_simulation(lanes, vehicles);

        // Draw the simulation
        draw_simulation(lanes, vehicles);

        // Sleep for 100 milliseconds
        usleep(100000);
    }

    return 0;
}