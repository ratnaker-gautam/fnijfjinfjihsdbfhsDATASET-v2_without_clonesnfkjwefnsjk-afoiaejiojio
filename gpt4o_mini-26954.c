//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 10
#define MAX_VEHICLES 20
#define ENTER 1
#define LEAVE -1

typedef struct {
    int position;
    char type; // 'C' for car, 'T' for truck
} Vehicle;

void initializeVehicles(Vehicle vehicles[], int total) {
    for (int i = 0; i < total; i++) {
        vehicles[i].position = -1; // -1 indicates that the vehicle hasn't entered yet
        vehicles[i].type = (rand() % 2 == 0) ? 'C' : 'T'; // Randomly assign 'C' or 'T'
    }
}

void printRoad(Vehicle vehicles[], int total) {
    char road[ROAD_LENGTH + 1];
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = '.';
    }
    road[ROAD_LENGTH] = '\0';

    for (int i = 0; i < total; i++) {
        if (vehicles[i].position >= 0 && vehicles[i].position < ROAD_LENGTH) {
            road[vehicles[i].position] = vehicles[i].type;
        }
    }
    printf("Road: %s\n", road);
}

int canEnter(Vehicle vehicles[], int total) {
    for (int i = 0; i < total; i++) {
        if (vehicles[i].position == -1) {
            return 1; // There is space for a vehicle to enter
        }
    }
    return 0; // No space available
}

void enterRoad(Vehicle *vehicle) {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        // Check if the position is free
        if (vehicle->position == -1 && i % 2 == 0) { // Cars can only enter at even positions
            vehicle->position = i;
            printf("A vehicle has entered the road: %c at position %d\n", vehicle->type, vehicle->position);
            break;
        }
    }
}

void moveVehicles(Vehicle vehicles[], int total) {
    for (int i = 0; i < total; i++) {
        if (vehicles[i].position >= 0) {
            // Move the vehicle forward if not at the end of the road
            if (vehicles[i].position < ROAD_LENGTH - 1) {
                vehicles[i].position++;
                printf("Vehicle %c moved to position %d\n", vehicles[i].type, vehicles[i].position);
            } else {
                printf("Vehicle %c has left the road from position %d\n", vehicles[i].type, vehicles[i].position);
                vehicles[i].position = -1; // Vehicle leaves the road
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Vehicle vehicles[MAX_VEHICLES];
    initializeVehicles(vehicles, MAX_VEHICLES);
    
    int totalVehicles = 0;

    while (totalVehicles < MAX_VEHICLES) {
        if (canEnter(vehicles, MAX_VEHICLES)) {
            enterRoad(&vehicles[totalVehicles]);
            totalVehicles++;
        }
        
        printRoad(vehicles, totalVehicles);
        moveVehicles(vehicles, totalVehicles);
        sleep(1); // Pause for a moment to simulate time
    }
    
    printf("All vehicles have processed their journey.\n");
    return 0;
}