//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    float speed; // Speed in km/h
    float distance_traveled; // Distance traveled in meters
    int battery_level; // Battery level percentage
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name, float speed, int battery_level) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = speed;
    vehicle->distance_traveled = 0;
    vehicle->battery_level = battery_level;
}

void driveVehicle(RemoteControlVehicle *vehicle, float hours) {
    if (vehicle->battery_level <= 0) {
        printf("Battery empty for vehicle %s!\n", vehicle->name);
        return;
    }
    vehicle->distance_traveled += vehicle->speed * (hours * 1000); // convert hours to meters
    vehicle->battery_level -= (int)(hours * 10); // Consuming 10% battery per hour
    if(vehicle->battery_level < 0) {
        vehicle->battery_level = 0; // Ensure battery doesn't go negative
    }
    printf("%s drove for %.2f hours at %.2f km/h, total distance: %.2f meters, battery level: %d%%.\n",
           vehicle->name, hours, vehicle->speed, vehicle->distance_traveled, vehicle->battery_level);
}

void rechargeVehicle(RemoteControlVehicle *vehicle) {
    vehicle->battery_level = 100; // Recharge to full battery
    printf("%s has been recharged to 100%% battery level.\n", vehicle->name);
}

void displayVehicleInfo(RemoteControlVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Speed: %.2f km/h\n", vehicle->speed);
    printf("Distance Traveled: %.2f meters\n", vehicle->distance_traveled);
    printf("Battery Level: %d%%\n", vehicle->battery_level);
}

void displayAllVehicles(RemoteControlVehicle vehicles[], int count) {
    printf("\n--- All Remote Control Vehicles ---\n");
    for (int i = 0; i < count; i++) {
        printf("Vehicle %d:\n", i + 1);
        displayVehicleInfo(&vehicles[i]);
        printf("-----------------------------\n");
    }
}

int main() {
    RemoteControlVehicle vehicles[MAX_VEHICLES];
    int vehicle_count = 0;
    
    initializeVehicle(&vehicles[vehicle_count++], "Speedster", 25.0, 100);
    initializeVehicle(&vehicles[vehicle_count++], "Crawler", 15.0, 80);
    initializeVehicle(&vehicles[vehicle_count++], "Jumper", 20.0, 90);
    
    int choice;
    float hours;

    while (1) {
        printf("Remote Control Vehicle Simulation Menu:\n");
        printf("1. Drive Vehicle\n");
        printf("2. Recharge Vehicle\n");
        printf("3. Display All Vehicles\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter vehicle number (1-%d): ", vehicle_count);
                int vehicle_no;
                scanf("%d", &vehicle_no);
                if (vehicle_no < 1 || vehicle_no > vehicle_count) {
                    printf("Invalid vehicle number!\n");
                    break;
                }
                printf("Enter hours to drive: ");
                scanf("%f", &hours);
                driveVehicle(&vehicles[vehicle_no - 1], hours);
                break;
            case 2:
                printf("Enter vehicle number (1-%d): ", vehicle_count);
                scanf("%d", &vehicle_no);
                if (vehicle_no < 1 || vehicle_no > vehicle_count) {
                    printf("Invalid vehicle number!\n");
                    break;
                }
                rechargeVehicle(&vehicles[vehicle_no - 1]);
                break;
            case 3:
                displayAllVehicles(vehicles, vehicle_count);
                break;
            case 4:
                printf("Exiting simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
        sleep(1); // Pause for a moment
    }

    return 0;
}