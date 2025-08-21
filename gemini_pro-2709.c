//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VEHICLES 100
#define SIMULATION_TIME 3600  // seconds

typedef struct {
    int id;
    int position;
    int speed;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];

// Initialize the simulation
void init_simulation() {
    srand(time(NULL));

    // Create vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i;
        vehicles[i].position = rand() % 1000;
        vehicles[i].speed = rand() % 100;
    }
}

// Update the simulation
void update_simulation() {
    // Update vehicle positions
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].position += vehicles[i].speed;
    }

    // Check for collisions
    for (int i = 0; i < MAX_VEHICLES; i++) {
        for (int j = i + 1; j < MAX_VEHICLES; j++) {
            if (vehicles[i].position == vehicles[j].position) {
                // Collision!
                printf("Collision between vehicles %d and %d at position %d\n", vehicles[i].id, vehicles[j].id, vehicles[i].position);
            }
        }
    }
}

// Run the simulation
void run_simulation() {
    init_simulation();

    for (int i = 0; i < SIMULATION_TIME; i++) {
        update_simulation();
    }
}

// Print the results
void print_results() {
    for (int i = 0; i < MAX_VEHICLES; i++) {
        printf("Vehicle %d: position %d, speed %d\n", vehicles[i].id, vehicles[i].position, vehicles[i].speed);
    }
}

int main() {
    run_simulation();
    print_results();
    return 0;
}