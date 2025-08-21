//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_VEHICLES 50
#define ROAD_LENGTH 100
#define MAX_SPEED 3

typedef struct Vehicle {
    int position;
    int speed;
    int id;
} Vehicle;

void initializeVehicles(Vehicle* vehicles, int count) {
    srand((unsigned int)time(NULL));
    for (int i = 0; i < count; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].position = rand() % ROAD_LENGTH;
        vehicles[i].speed = rand() % MAX_SPEED + 1; // Speed between 1 and MAX_SPEED
    }
}

void printRoad(Vehicle* vehicles, int count) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < count; i++) {
        if (vehicles[i].position < ROAD_LENGTH) {
            road[vehicles[i].position] = 'A' + vehicles[i].id - 1;
        }
    }

    printf("%s\n", road);
}

void updatePositions(Vehicle* vehicles, int count) {
    for (int i = 0; i < count; i++) {
        vehicles[i].position += vehicles[i].speed;

        // Wrap around if the vehicle exits the road
        if (vehicles[i].position >= ROAD_LENGTH) {
            vehicles[i].position = 0;
        }
    }
}

void simulateTraffic(int vehicleCount, int iterations) {
    Vehicle vehicles[MAX_VEHICLES];
    initializeVehicles(vehicles, vehicleCount);
    
    for (int i = 0; i < iterations; i++) {
        printf("Iteration %d:\n", i + 1);
        printRoad(vehicles, vehicleCount);
        updatePositions(vehicles, vehicleCount);
        usleep(100000); // sleep for 0.1 seconds
    }
}

int main() {
    printf("***** Welcome to the Apocalyptic Traffic Flow Simulation *****\n");
    int vehicleCount = rand() % MAX_VEHICLES + 1; // Randomly generate number of vehicles
    printf("Number of vehicles: %d\n", vehicleCount);

    int iterations = 10; // Run the simulation for a fixed number of iterations
    simulateTraffic(vehicleCount, iterations);

    printf("Simulation ended. The road may still be in chaos!\n");
    return 0;
}