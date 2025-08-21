//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define PI 3.14159
#define MAX_VEHICLES 10

typedef struct {
    int id;
    double position[2]; // position[0] = x, position[1] = y
    double speed;       // speed in units per second
    double direction;   // angle in radians
} RemoteControlVehicle;

typedef struct {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicleCount;
} VehicleSimulation;

void initializeSimulation(VehicleSimulation *sim) {
    sim->vehicleCount = 0;
    for (int i = 0; i < MAX_VEHICLES; i++) {
        sim->vehicles[i].id = -1; // Invalid ID indicates no vehicle
    }
}

int addVehicle(VehicleSimulation *sim, double x, double y, double speed, double direction) {
    if (sim->vehicleCount >= MAX_VEHICLES) {
        printf("Cannot add more vehicles.\n");
        return -1;
    }
    int id = sim->vehicleCount;
    sim->vehicles[id].id = id;
    sim->vehicles[id].position[0] = x;
    sim->vehicles[id].position[1] = y;
    sim->vehicles[id].speed = speed;
    sim->vehicles[id].direction = direction;
    sim->vehicleCount++;
    
    printf("Added Vehicle ID: %d at position (%.2f, %.2f) with speed %.2f and direction %.2f radians\n",
           id, x, y, speed, direction);
    return id;
}

void updateVehiclePosition(RemoteControlVehicle *vehicle, double dt) {
    vehicle->position[0] += vehicle->speed * cos(vehicle->direction) * dt;
    vehicle->position[1] += vehicle->speed * sin(vehicle->direction) * dt;
}

void printVehiclePosition(RemoteControlVehicle *vehicle) {
    printf("Vehicle ID: %d is at position (%.2f, %.2f)\n",
           vehicle->id, vehicle->position[0], vehicle->position[1]);
}

void simulateTimeStep(VehicleSimulation *sim, double dt) {
    for (int i = 0; i < sim->vehicleCount; i++) {
        updateVehiclePosition(&sim->vehicles[i], dt);
        printVehiclePosition(&sim->vehicles[i]);
    }
}

void changeVehicleDirection(RemoteControlVehicle *vehicle, double newDirection) {
    vehicle->direction = newDirection;
    printf("Vehicle ID: %d direction changed to %.2f radians\n", vehicle->id, vehicle->direction);
}

int main() {
    VehicleSimulation sim;
    initializeSimulation(&sim);

    addVehicle(&sim, 0.0, 0.0, 1.0, 0.0);       // Vehicle 0
    addVehicle(&sim, 5.0, 5.0, 1.5, PI/4);      // Vehicle 1
    addVehicle(&sim, -3.0, 2.0, 2.0, -PI/3);    // Vehicle 2

    double timeStep = 1.0; // 1 second time steps
    int steps = 5;         // Run for 5 time steps

    for (int i = 0; i < steps; i++) {
        printf("--- Time Step %d ---\n", i + 1);
        simulateTimeStep(&sim, timeStep);

        // Change direction for the second vehicle randomly
        if (i == 2) {
            changeVehicleDirection(&sim.vehicles[1], PI / 2); // Change direction to 90 degrees
        }
        
        sleep(1); // Delay to simulate real-time operation
    }

    printf("Simulation ended.\n");
    return 0;
}