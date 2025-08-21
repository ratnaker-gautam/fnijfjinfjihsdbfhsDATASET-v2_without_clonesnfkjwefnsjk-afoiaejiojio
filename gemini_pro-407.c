//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: Sherlock Holmes
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define NUM_VEHICLES 100
#define SPEED_LIMIT 50
#define ROAD_LENGTH 1000

typedef struct {
    int id;
    int speed;
    int position;
} Vehicle;

// Initialize vehicles with random speeds and positions
void initialize_vehicles(Vehicle *vehicles)
{
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].speed = rand() % SPEED_LIMIT + 1;
        vehicles[i].position = rand() % ROAD_LENGTH;
    }
}

// Update vehicle positions based on their speeds
void update_positions(Vehicle *vehicles)
{
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].position += vehicles[i].speed;

        // Wrap around if vehicle reaches the end of the road
        if (vehicles[i].position > ROAD_LENGTH) {
            vehicles[i].position -= ROAD_LENGTH;
        }
    }
}

// Check for collisions between vehicles
int check_collisions(Vehicle *vehicles)
{
    for (int i = 0; i < NUM_VEHICLES; i++) {
        for (int j = i + 1; j < NUM_VEHICLES; j++) {
            if (vehicles[i].position == vehicles[j].position) {
                return 1;
            }
        }
    }

    return 0;
}

// Print the status of the traffic simulation
void print_status(Vehicle *vehicles)
{
    printf("Sherlock Holmes Traffic Flow Simulation\n\n");
    printf("Time: %d\n", clock());
    printf("-------------------------------------------\n");
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: Speed %d, Position %d\n", vehicles[i].id, vehicles[i].speed, vehicles[i].position);
    }
    printf("-------------------------------------------\n\n");
}

int main()
{
    // Initialize random number generator
    srand(time(NULL));

    // Initialize vehicles
    Vehicle vehicles[NUM_VEHICLES];
    initialize_vehicles(vehicles);

    // Run the simulation for a specified number of time steps
    int time_steps = 100;
    for (int t = 0; t < time_steps; t++) {
        // Update vehicle positions
        update_positions(vehicles);

        // Check for collisions
        int collision = check_collisions(vehicles);
        if (collision) {
            printf("Collision detected at time %d\n", t);
            break;
        }

        // Print the status of the simulation
        print_status(vehicles);
    }

    return 0;
}