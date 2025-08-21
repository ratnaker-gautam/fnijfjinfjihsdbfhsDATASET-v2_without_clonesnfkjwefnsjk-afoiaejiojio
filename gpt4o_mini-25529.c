//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#define MAX_NAME_LEN 30
#define MAX_VEHICLES 5

typedef struct {
    char name[MAX_NAME_LEN];
    int speed;
    int battery;
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle, char *name, int speed, int battery) {
    strncpy(vehicle->name, name, MAX_NAME_LEN - 1);
    vehicle->name[MAX_NAME_LEN - 1] = '\0';
    vehicle->speed = speed;
    vehicle->battery = battery;
}

void displayVehicleStatus(RCVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Battery Level: %d%%\n", vehicle->battery);
}

void driveVehicle(RCVehicle *vehicle, int duration) {
    printf("Driving %s for %d seconds...\n", vehicle->name, duration);
    if (vehicle->battery <= 0) {
        printf("Battery is dead! Please recharge.\n");
    } else {
        vehicle->battery -= duration / 2;  // Battery consumption per second
        if (vehicle->battery < 0) {
            vehicle->battery = 0; // Prevent negative battery
        }
        printf("%s has %d%% battery left.\n", vehicle->name, vehicle->battery);
    }
}

void rechargeVehicle(RCVehicle *vehicle) {
    printf("Recharging %s...\n", vehicle->name);
    vehicle->battery = 100; // Recharge to full
    printf("%s is fully recharged to 100%% battery.\n", vehicle->name);
}

void listVehicles(RCVehicle *vehicles, int count) {
    printf("List of RC Vehicles:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, vehicles[i].name);
    }
}

void displayMenu() {
    printf("\nRC Vehicle Control Simulation Menu:\n");
    printf("1. List Vehicles\n");
    printf("2. Drive Vehicle\n");
    printf("3. Recharge Vehicle\n");
    printf("4. Exit\n");
}

int main() {
    RCVehicle vehicles[MAX_VEHICLES];
    int vehicleCount = 0;
    int choice, duration, vehicleIndex;

    initializeVehicle(&vehicles[vehicleCount++], "Speedster", 20, 100);
    initializeVehicle(&vehicles[vehicleCount++], "Thunderbolt", 25, 100);
    initializeVehicle(&vehicles[vehicleCount++], "Racer", 30, 100);
    initializeVehicle(&vehicles[vehicleCount++], "Traveler", 15, 100);
    initializeVehicle(&vehicles[vehicleCount++], "Charger", 10, 100);

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                listVehicles(vehicles, vehicleCount);
                break;
            case 2:
                printf("Select vehicle index (1 to %d): ", vehicleCount);
                scanf("%d", &vehicleIndex);
                if (vehicleIndex < 1 || vehicleIndex > vehicleCount) {
                    printf("Invalid vehicle selection.\n");
                } else {
                    printf("Enter duration to drive (in seconds): ");
                    scanf("%d", &duration);
                    driveVehicle(&vehicles[vehicleIndex - 1], duration);
                }
                break;
            case 3:
                printf("Select vehicle index (1 to %d): ", vehicleCount);
                scanf("%d", &vehicleIndex);
                if (vehicleIndex < 1 || vehicleIndex > vehicleCount) {
                    printf("Invalid vehicle selection.\n");
                } else {
                    rechargeVehicle(&vehicles[vehicleIndex - 1]);
                }
                break;
            case 4:
                printf("Exiting simulation... Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
        sleep(1); // pause for a second before next iteration
    }
    return 0;
}