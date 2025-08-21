//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

#define MAX_VEHICLES 5
#define MIN_SPEED 1
#define MAX_SPEED 10
#define MAX_BATTERY_CAPACITY 100
#define TICK_INTERVAL 500 // in milliseconds

typedef struct {
    int id;
    int speed;
    int battery;
    int x;
    int y;
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle* vehicle, int id) {
    vehicle->id = id;
    vehicle->speed = (rand() % (MAX_SPEED - MIN_SPEED + 1)) + MIN_SPEED;
    vehicle->battery = MAX_BATTERY_CAPACITY; // Start with full battery
    vehicle->x = 0;
    vehicle->y = 0;
}

void moveVehicle(RemoteControlVehicle* vehicle) {
    if (vehicle->battery <= 0) {
        printf("Vehicle %d is out of battery and cannot move.\n", vehicle->id);
        return;
    }

    vehicle->x += vehicle->speed;
    vehicle->y += vehicle->speed;
    vehicle->battery -= (vehicle->speed / 2); // Consume battery based on speed

    printf("Vehicle %d moved to position (%d, %d) with speed %d. Battery: %d\n",
           vehicle->id, vehicle->x, vehicle->y, vehicle->speed, vehicle->battery);
}

void displayVehicleStatus(RemoteControlVehicle* vehicle) {
    printf("Status of Vehicle %d:\n", vehicle->id);
    printf("  Position: (%d, %d)\n", vehicle->x, vehicle->y);
    printf("  Speed: %d\n", vehicle->speed);
    printf("  Battery: %d\n", vehicle->battery);
}

void rechargeBattery(RemoteControlVehicle* vehicle) {
    vehicle->battery = MAX_BATTERY_CAPACITY;
    printf("Vehicle %d has been recharged to full battery.\n", vehicle->id);
}

void simulateVehicleMovement(RemoteControlVehicle* vehicles, int numVehicles) {
    for (int i = 0; i < numVehicles; i++) {
        moveVehicle(&vehicles[i]);
        usleep(TICK_INTERVAL * 1000);
    }
}

int main() {
    srand(time(NULL));

    RemoteControlVehicle vehicles[MAX_VEHICLES];

    // Initialize vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        initializeVehicle(&vehicles[i], i + 1);
    }

    // Simulation loop
    while (true) {
        simulateVehicleMovement(vehicles, MAX_VEHICLES);

        // Display status
        for (int i = 0; i < MAX_VEHICLES; i++) {
            displayVehicleStatus(&vehicles[i]);

            // Check if vehicle needs recharge
            if (vehicles[i].battery <= 0) {
                rechargeBattery(&vehicles[i]);
            }
        }

        // Sleep for a brief period to allow the user to observe the output
        usleep(2000 * 1000); // 2 seconds
    }

    return 0;
}