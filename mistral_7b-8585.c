//MISTRAL-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Structure definition for a remote control vehicle
typedef struct {
    int x;
    int y;
    int speed;
    char direction;
} RemoteControlVehicle;

// Function to initialize the vehicle
void initVehicle(RemoteControlVehicle* vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->speed = 0;
    vehicle->direction = 'E'; // East
}

// Function to control the vehicle
void controlVehicle(RemoteControlVehicle* vehicle, char command) {
    switch (command) {
        case 'F': // Forward
            vehicle->speed += 5;
            if (vehicle->speed > 20) {
                vehicle->speed = 20;
            }
            break;
        case 'B': // Backward
            vehicle->speed -= 5;
            if (vehicle->speed < -20) {
                vehicle->speed = -20;
            }
            break;
        case 'L': // Left
            vehicle->direction = (vehicle->direction == 'N') ? 'W' : (vehicle->direction == 'S') ? 'E' : 'N';
            break;
        case 'R': // Right
            vehicle->direction = (vehicle->direction == 'N') ? 'E' : (vehicle->direction == 'S') ? 'W' : 'N';
            break;
        default:
            printf("Invalid command.\n");
            break;
    }
}

// Function to display the vehicle's current status
void displayStatus(RemoteControlVehicle vehicle) {
    printf("Current position: (%d, %d)\n", vehicle.x, vehicle.y);
    printf("Current speed: %d\n", vehicle.speed);
    printf("Current direction: %c\n", vehicle.direction);
}

int main() {
    RemoteControlVehicle myVehicle;

    initVehicle(&myVehicle);

    printf("Initial status:\n");
    displayStatus(myVehicle);

    controlVehicle(&myVehicle, 'F');
    printf("\nStatus after moving forward:\n");
    displayStatus(myVehicle);

    controlVehicle(&myVehicle, 'L');
    controlVehicle(&myVehicle, 'L');
    printf("\nStatus after turning left twice:\n");
    displayStatus(myVehicle);

    controlVehicle(&myVehicle, 'B');
    controlVehicle(&myVehicle, 'B');
    printf("\nStatus after moving backward twice:\n");
    displayStatus(myVehicle);

    controlVehicle(&myVehicle, 'R');
    controlVehicle(&myVehicle, 'R');
    printf("\nStatus after turning right twice:\n");
    displayStatus(myVehicle);

    return 0;
}