//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 5
#define SIMULATION_DURATION 30 // in seconds

typedef enum { STOPPED, MOVING } VehicleState;

typedef struct {
    int id;
    VehicleState state;
    int speed; // Speed in km/h
    float distance; // Distance covered in km
} Vehicle;

void initializeVehicles(Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].state = STOPPED;
        vehicles[i].speed = 0;
        vehicles[i].distance = 0.0;
        printf("Vehicle %d initialized.\n", vehicles[i].id);
    }
}

void startVehicle(Vehicle *v, int speed) {
    v->state = MOVING;
    v->speed = speed;
    printf("Vehicle %d started at speed %d km/h.\n", v->id, speed);
}

void stopVehicle(Vehicle *v) {
    v->state = STOPPED;
    v->speed = 0;
    printf("Vehicle %d stopped.\n", v->id);
}

void updateDistance(Vehicle *v, float timeInHours) {
    if (v->state == MOVING) {
        v->distance += v->speed * timeInHours; // distance = speed * time
    }
}

void displayVehicleStatus(Vehicle vehicles[], int count) {
    printf("\nCurrent Status of Vehicles:\n");
    printf("---------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Vehicle ID: %d | State: %s | Speed: %d km/h | Distance: %.2f km\n",
                vehicles[i].id,
                vehicles[i].state == MOVING ? "Moving" : "Stopped",
                vehicles[i].speed,
                vehicles[i].distance);
    }
    printf("---------------------------\n");
}

void simulateVehicles(Vehicle vehicles[], int count) {
    time_t startTime = time(NULL);
    while (difftime(time(NULL), startTime) < SIMULATION_DURATION) {
        for (int i = 0; i < count; i++) {
            if (rand() % 2 == 0) {
                startVehicle(&vehicles[i], rand() % 101); // Random speed up to 100 km/h
            } else {
                stopVehicle(&vehicles[i]);
            }
            updateDistance(&vehicles[i], 1.0 / 3600); // Simulate 1 second of travel
        }
        displayVehicleStatus(vehicles, count);
        sleep(1); // Wait for a second before next update
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generator
    
    Vehicle vehicles[MAX_VEHICLES];
    initializeVehicles(vehicles, MAX_VEHICLES);

    printf("\n---- Remote Control Vehicle Simulation Started ----\n");
    simulateVehicles(vehicles, MAX_VEHICLES);
    printf("---- Simulation Ended ----\n");

    return 0;
}