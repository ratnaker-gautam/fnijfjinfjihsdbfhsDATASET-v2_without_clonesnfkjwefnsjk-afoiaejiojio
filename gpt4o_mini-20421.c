//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Define the vehicle structure
typedef struct {
    char name[50];
    int positionX;
    int positionY;
    int speed;
    int batteryLevel;
} RemoteControlVehicle;

// Function declarations
void initializeVehicle(RemoteControlVehicle *vehicle, const char *name);
void displayStatus(RemoteControlVehicle *vehicle);
void moveVehicle(RemoteControlVehicle *vehicle, int deltaX, int deltaY);
void rechargeBattery(RemoteControlVehicle *vehicle);
void simulateVehicle(RemoteControlVehicle *vehicle);

int main() {
    RemoteControlVehicle myVehicle;
    initializeVehicle(&myVehicle, "Robo Racer");

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Use WASD to move the vehicle (W=Up, A=Left, S=Down, D=Right).\n");
    printf("Press 'R' to recharge the battery, or 'Q' to quit the simulation.\n");

    simulateVehicle(&myVehicle);

    return 0;
}

// Initialize the vehicle with default values
void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, sizeof(vehicle->name));
    vehicle->positionX = 0;
    vehicle->positionY = 0;
    vehicle->speed = 0;
    vehicle->batteryLevel = 100;
}

// Display the current status of the vehicle
void displayStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Position: (%d, %d)\n", vehicle->positionX, vehicle->positionY);
    printf("Speed: %d\n", vehicle->speed);
    printf("Battery Level: %d%%\n", vehicle->batteryLevel);
}

// Move the vehicle based on user input
void moveVehicle(RemoteControlVehicle *vehicle, int deltaX, int deltaY) {
    if (vehicle->batteryLevel <= 0) {
        printf("The battery is empty! Please recharge the vehicle.\n");
        return;
    }

    vehicle->positionX += deltaX;
    vehicle->positionY += deltaY;

    vehicle->batteryLevel -= 10; // Decrease battery level with every move
    if (vehicle->batteryLevel < 0) {
        vehicle->batteryLevel = 0;
    }

    printf("%s moved to (%d, %d)\n", vehicle->name, vehicle->positionX, vehicle->positionY);
}

// Recharge the vehicle's battery
void rechargeBattery(RemoteControlVehicle *vehicle) {
    vehicle->batteryLevel = 100; // Recharge battery to full
    printf("%s has been recharged to 100%% battery level.\n", vehicle->name);
}

// Simulate vehicle operations in a loop
void simulateVehicle(RemoteControlVehicle *vehicle) {
    char action;

    while (1) {
        displayStatus(vehicle);
        printf("Choose an action: ");
        action = getchar();
        getchar(); // consume newline character

        // Decide the action based on user input
        switch (action) {
            case 'W': case 'w':
                moveVehicle(vehicle, 0, 1);
                break;
            case 'A': case 'a':
                moveVehicle(vehicle, -1, 0);
                break;
            case 'S': case 's':
                moveVehicle(vehicle, 0, -1);
                break;
            case 'D': case 'd':
                moveVehicle(vehicle, 1, 0);
                break;
            case 'R': case 'r':
                rechargeBattery(vehicle);
                break;
            case 'Q': case 'q':
                printf("Exiting the simulation. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid action! Please try again.\n");
                break;
        }

        usleep(500000); // Sleep for 500 milliseconds
    }
}