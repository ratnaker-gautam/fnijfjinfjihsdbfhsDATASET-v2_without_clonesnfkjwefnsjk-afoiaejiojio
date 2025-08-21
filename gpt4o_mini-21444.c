//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define NAME_LENGTH 20

typedef enum {
    IDLE,
    MOVING,
    TURNING_LEFT,
    TURNING_RIGHT
} VehicleState;

typedef struct {
    char name[NAME_LENGTH];
    VehicleState state;
    int position;
    int speed;
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, NAME_LENGTH);
    vehicle->state = IDLE;
    vehicle->position = 0;
    vehicle->speed = 0;
}

void printVehicleStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("State: %s\n", vehicle->state == IDLE ? "IDLE" : 
                            vehicle->state == MOVING ? "MOVING" :
                            vehicle->state == TURNING_LEFT ? "TURNING LEFT" : 
                            "TURNING RIGHT");
    printf("Position: %d\n", vehicle->position);
    printf("Speed: %d\n\n", vehicle->speed);
}

void moveVehicle(RemoteControlVehicle *vehicle, int speed) {
    vehicle->state = MOVING;
    vehicle->speed = speed;
    vehicle->position += speed;
    printf("%s is moving at speed %d\n", vehicle->name, speed);
}

void turnLeft(RemoteControlVehicle *vehicle) {
    vehicle->state = TURNING_LEFT;
    printf("%s is turning left\n", vehicle->name);
}

void turnRight(RemoteControlVehicle *vehicle) {
    vehicle->state = TURNING_RIGHT;
    printf("%s is turning right\n", vehicle->name);
}

void stopVehicle(RemoteControlVehicle *vehicle) {
    vehicle->state = IDLE;
    vehicle->speed = 0;
    printf("%s has stopped\n", vehicle->name);
}

void simulateVehicles(RemoteControlVehicle *vehicles, int count) {
    for (int i = 0; i < count; i++) {
        printVehicleStatus(&vehicles[i]);
        switch (i % 4) {
            case 0:
                moveVehicle(&vehicles[i], 5 + i); // varying speeds
                break;
            case 1:
                turnLeft(&vehicles[i]);
                break;
            case 2:
                turnRight(&vehicles[i]);
                break;
            case 3:
                stopVehicle(&vehicles[i]);
                break;
        }
        sleep(1); // wait for a second between actions
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];

    printf("Remote Control Vehicle Simulation\n");
    printf("===============================\n");

    char names[MAX_VEHICLES][NAME_LENGTH] = {
        "Car_One", "Car_Two", "Car_Three",
        "Car_Four", "Car_Five", "Car_Six",
        "Car_Seven", "Car_Eight", "Car_Nine", "Car_Ten"
    };

    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], names[i]);
    }

    // Simulation loop
    int simulationRounds = 5; // run the simulation for a set number of rounds
    for (int round = 0; round < simulationRounds; round++) {
        printf("\n--- Simulation Round %d ---\n", round + 1);
        simulateVehicles(vehicles, MAX_VEHICLES);
    }

    printf("Simulation complete.\n");
    return 0;
}