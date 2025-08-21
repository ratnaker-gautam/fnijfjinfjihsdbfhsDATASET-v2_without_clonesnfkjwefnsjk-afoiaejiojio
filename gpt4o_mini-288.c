//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_VEHICLES 10
#define GREEN_LIGHT_DURATION 5
#define RED_LIGHT_DURATION 5

typedef struct {
    int id;
    char type; // 'C' for car, 'B' for bike, 'T' for truck
} Vehicle;

typedef struct {
    Vehicle vehicles[MAX_VEHICLES];
    int count;
} Traffic;

void initializeTraffic(Traffic *traffic) {
    traffic->count = 0;
}

void generateVehicle(Traffic *traffic) {
    if (traffic->count < MAX_VEHICLES) {
        Vehicle newVehicle;
        newVehicle.id = traffic->count + 1;
        int vehicleType = rand() % 3; // 0: Car, 1: Bike, 2: Truck
        if (vehicleType == 0) newVehicle.type = 'C';
        else if (vehicleType == 1) newVehicle.type = 'B';
        else newVehicle.type = 'T';

        traffic->vehicles[traffic->count] = newVehicle;
        traffic->count++;
        printf("Vehicle ID: %d, Type: %c has arrived at the intersection.\n", newVehicle.id, newVehicle.type);
    }
}

void redLight() {
    printf("\nRed Light: Stop all vehicles!\n");
    sleep(RED_LIGHT_DURATION);
}

void greenLight(Traffic *traffic) {
    printf("\nGreen Light: Vehicles can pass through!\n");
    for (int i = 0; i < traffic->count; i++) {
        printf("Vehicle ID: %d, Type: %c is passing through the intersection.\n",
               traffic->vehicles[i].id, traffic->vehicles[i].type);
    }
    sleep(GREEN_LIGHT_DURATION);
    // Reset traffic after green light phase
    traffic->count = 0;
}

void runTrafficSimulation() {
    Traffic traffic;
    initializeTraffic(&traffic);
    srand(time(NULL));

    while (1) {
        // Generate random vehicles at the start of each loop iteration
        int vehiclesToGenerate = rand() % 6; // Generate up to 5 vehicles
        for (int i = 0; i < vehiclesToGenerate; i++) {
            generateVehicle(&traffic);
        }

        // Traffic light simulation
        greenLight(&traffic);
        redLight();
    }
}

int main() {
    printf("Traffic Flow Simulation\n");
    runTrafficSimulation();
    
    return 0;
}