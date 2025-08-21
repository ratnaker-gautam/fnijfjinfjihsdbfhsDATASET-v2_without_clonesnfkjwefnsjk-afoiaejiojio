//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define ROAD_LENGTH 30  // Length of the road
#define VEHICLE_SYMBOL 'V'  // Symbol representing vehicles
#define EMPTY_SYMBOL '-'  // Symbol for empty space

typedef struct {
    int position;  // Current position of the vehicle on the road
    int speed;     // Speed of the vehicle (1 or 2)
} Vehicle;

void initialize_vehicle(Vehicle* vehicle) {
    vehicle->position = 0;  // Start at the beginning of the road
    vehicle->speed = 1 + rand() % 2;  // Speed can be either 1 or 2
}

void move_vehicle(Vehicle* vehicle) {
    vehicle->position += vehicle->speed;
    if (vehicle->position >= ROAD_LENGTH) {
        vehicle->position = ROAD_LENGTH - 1;  // Stop at the end of the road
    }
}

void print_road(Vehicle* vehicles, int num_vehicles) {
    char road[ROAD_LENGTH + 1];  // Create road representation
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY_SYMBOL;  // Initialize road as empty
    }
    road[ROAD_LENGTH] = '\0';  // Null-terminate the string

    for (int i = 0; i < num_vehicles; i++) {
        if (vehicles[i].position < ROAD_LENGTH) {
            road[vehicles[i].position] = VEHICLE_SYMBOL;  // Place vehicle on the road
        }
    }

    printf("\r%s", road);  // Print current state of the road
    fflush(stdout);
}

bool all_vehicles_ended(Vehicle* vehicles, int num_vehicles) {
    for (int i = 0; i < num_vehicles; i++) {
        if (vehicles[i].position < ROAD_LENGTH - 1) {
            return false;  // If any vehicle hasn't reached the end
        }
    }
    return true;  // All vehicles have reached the end
}

int main() {
    srand(time(NULL));  // Seed random number generator

    const int num_vehicles = 5;  // Number of vehicles on the road
    Vehicle vehicles[num_vehicles];  // Array of vehicles

    // Initialize vehicles
    for (int i = 0; i < num_vehicles; i++) {
        initialize_vehicle(&vehicles[i]);
    }

    printf("Traffic Flow Simulation\n");
    while (!all_vehicles_ended(vehicles, num_vehicles)) {
        print_road(vehicles, num_vehicles);  // Print the current state of the road
        for (int i = 0; i < num_vehicles; i++) {
            move_vehicle(&vehicles[i]);  // Move each vehicle
        }
        usleep(500000);  // Pause for half a second
    }

    printf("\nAll vehicles have reached the end of the road.\n");
    return 0;
}