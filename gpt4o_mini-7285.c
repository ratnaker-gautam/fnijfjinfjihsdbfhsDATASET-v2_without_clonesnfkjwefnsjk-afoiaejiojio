//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Define the vehicle parameters
#define MAX_SPEED 100
#define MIN_SPEED 0
#define MAX_BATTERY 100
#define MIN_BATTERY 0

typedef struct {
    char name[50];
    int speed;
    int battery_level;
    int is_running;
} RemoteControlVehicle;

// Function to initialize the vehicle
void init_vehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name) - 1);
    vehicle->speed = 0;
    vehicle->battery_level = MAX_BATTERY;
    vehicle->is_running = 0;
}

// Function to start the vehicle
void start_vehicle(RemoteControlVehicle *vehicle) {
    if (vehicle->battery_level > 0) {
        vehicle->is_running = 1;
        printf("%s started.\n", vehicle->name);
    } else {
        printf("Cannot start %s. Battery is empty!\n", vehicle->name);
    }
}

// Function to stop the vehicle
void stop_vehicle(RemoteControlVehicle *vehicle) {
    vehicle->is_running = 0;
    vehicle->speed = 0;
    printf("%s stopped.\n", vehicle->name);
}

// Function to accelerate the vehicle
void accelerate(RemoteControlVehicle *vehicle, int amount) {
    if (vehicle->is_running) {
        vehicle->speed += amount;
        if (vehicle->speed > MAX_SPEED) {
            vehicle->speed = MAX_SPEED;
        }
        vehicle->battery_level -= amount / 10; // Drain battery while accelerating
        if (vehicle->battery_level < MIN_BATTERY) {
            vehicle->battery_level = MIN_BATTERY;
            stop_vehicle(vehicle);
        }
        printf("%s is accelerating. Current speed: %d km/h, Battery level: %d%%\n", vehicle->name, vehicle->speed, vehicle->battery_level);
    } else {
        printf("%s is not running. Please start the vehicle first.\n", vehicle->name);
    }
}

// Function to decelerate the vehicle
void decelerate(RemoteControlVehicle *vehicle, int amount) {
    if (vehicle->is_running) {
        vehicle->speed -= amount;
        if (vehicle->speed < MIN_SPEED) {
            vehicle->speed = MIN_SPEED;
        }
        printf("%s is decelerating. Current speed: %d km/h, Battery level: %d%%\n", vehicle->name, vehicle->speed, vehicle->battery_level);
    } else {
        printf("%s is not running. Please start the vehicle first.\n", vehicle->name);
    }
}

// Function to show vehicle status
void show_status(RemoteControlVehicle *vehicle) {
    printf("Vehicle Status:\n");
    printf("Name: %s\n", vehicle->name);
    printf("Speed: %d km/h\n", vehicle->speed);
    printf("Battery Level: %d%%\n", vehicle->battery_level);
    printf("Is Running: %s\n", vehicle->is_running ? "Yes" : "No");
}

// Main program
int main() {
    RemoteControlVehicle myCar;
    init_vehicle(&myCar, "Robo Racer");

    int choice, amount;

    while (1) {
        printf("\nRemote Control Vehicle Menu:\n");
        printf("1. Start Vehicle\n");
        printf("2. Stop Vehicle\n");
        printf("3. Accelerate\n");
        printf("4. Decelerate\n");
        printf("5. Show Status\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                start_vehicle(&myCar);
                break;
            case 2:
                stop_vehicle(&myCar);
                break;
            case 3:
                printf("Enter amount to accelerate: ");
                scanf("%d", &amount);
                accelerate(&myCar, amount);
                break;
            case 4:
                printf("Enter amount to decelerate: ");
                scanf("%d", &amount);
                decelerate(&myCar, amount);
                break;
            case 5:
                show_status(&myCar);
                break;
            case 6:
                printf("Exiting the simulation.\n");
                exit(0);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
        sleep(1); // To ease the flow of the simulation
    }

    return 0;
}