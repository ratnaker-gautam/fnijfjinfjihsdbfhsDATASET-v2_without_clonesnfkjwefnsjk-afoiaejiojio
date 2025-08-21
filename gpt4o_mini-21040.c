//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define NUM_VEHICLES 5
#define SIMULATION_STEPS 20

typedef struct {
    int position; // Current position of the vehicle on the road
    int speed;    // Current speed of the vehicle
    int id;       // Unique identifier for the vehicle
} Vehicle;

void initializeVehicles(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = rand() % ROAD_LENGTH;
        vehicles[i].speed = (rand() % 3) + 1; // Speed between 1 and 3
    }
}

void moveVehicles(Vehicle vehicles[]) {
    for (int i = 0; i < NUM_VEHICLES; i++) {
        vehicles[i].position = (vehicles[i].position + vehicles[i].speed) % ROAD_LENGTH;
    }
}

void printRoad(Vehicle vehicles[]) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';
    
    for (int i = 0; i < NUM_VEHICLES; i++) {
        road[vehicles[i].position] = '0' + vehicles[i].id; // Display vehicle id
    }
    
    printf("%s\n", road);
}

void displayVehicleInfo(Vehicle vehicles[]) {
    printf("Vehicle Info:\n");
    for (int i = 0; i < NUM_VEHICLES; i++) {
        printf("Vehicle %d: Position: %d, Speed: %d\n", vehicles[i].id, vehicles[i].position, vehicles[i].speed);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    Vehicle vehicles[NUM_VEHICLES];

    initializeVehicles(vehicles);

    printf("Welcome to the Traffic Flow Simulation!\n");
    printf("Let's see how our vehicles move on the road over time:\n\n");

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("Step %d:\n", step + 1);
        printRoad(vehicles);
        displayVehicleInfo(vehicles);
        moveVehicles(vehicles);
        usleep(500000); // Sleep for 0.5 seconds for better visualization
        printf("-------------------------------\n");
    }

    printf("Simulation complete! Safe travels!\n");
    return 0;
}