//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_SPEED 20

typedef struct {
    char name[20];
    int speed; // in km/h
    int position; // in meters
    int isActive;
} Vehicle;

void initializeVehicle(Vehicle *v, const char* name) {
    snprintf(v->name, sizeof(v->name), "%s", name);
    v->speed = 0;
    v->position = 0;
    v->isActive = 1; // Active by default
}

void setSpeed(Vehicle *v, int speed) {
    if (speed < 0 || speed > MAX_SPEED) {
        printf("Error: Speed should be between 0 and %d km/h.\n", MAX_SPEED);
    } else {
        v->speed = speed;
        printf("%s is now moving at %d km/h.\n", v->name, v->speed);
    }
}

void moveVehicle(Vehicle *v) {
    if (v->isActive) {
        v->position += v->speed;
        printf("%s moved. Current position: %d meters.\n", v->name, v->position);
    } else {
        printf("%s is not active.\n", v->name);
    }
}

void deactivateVehicle(Vehicle *v) {
    v->isActive = 0;
    printf("%s has been deactivated.\n", v->name);
}

void printVehicleStatus(const Vehicle *v) {
    printf("Vehicle Name: %s\n", v->name);
    printf("Speed: %d km/h\n", v->speed);
    printf("Position: %d meters\n", v->position);
    printf("Status: %s\n", v->isActive ? "Active" : "Inactive");
}

void simulate(Vehicle *vehicles, int numVehicles, int duration) {
    for (int t = 0; t < duration; t++) {
        printf("\n--- Simulation Time: %d seconds ---\n", t + 1);
        for (int i = 0; i < numVehicles; i++) {
            if (vehicles[i].isActive) {
                moveVehicle(&vehicles[i]);
            }
        }
        sleep(1); // Simulate the passage of time
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    int numVehicles = 0;

    printf("Welcome to the Remote Control Vehicle Simulation!\n");

    // Initialize some vehicles
    initializeVehicle(&vehicles[numVehicles++], "Racer1");
    initializeVehicle(&vehicles[numVehicles++], "Drifter2");
    initializeVehicle(&vehicles[numVehicles++], "MonsterTruck");

    // Set speeds for the vehicles
    setSpeed(&vehicles[0], 15); // Racer1
    setSpeed(&vehicles[1], 10); // Drifter2
    setSpeed(&vehicles[2], 20); // MonsterTruck

    // Simulate for 5 seconds
    simulate(vehicles, numVehicles, 5);

    // Print final status of vehicles
    printf("\n--- Final Vehicle Status ---\n");
    for (int i = 0; i < numVehicles; i++) {
        printVehicleStatus(&vehicles[i]);
    }

    // Deactivate one vehicle and continue simulation
    deactivateVehicle(&vehicles[1]); // Deactivate Drifter2
    printf("\nContinuing simulation after deactivation...\n");
    simulate(vehicles, numVehicles, 5);

    printf("Simulation completed!\n");
    return 0;
}