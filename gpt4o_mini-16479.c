//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SPEED 100
#define MIN_SPEED 0

typedef struct {
    char name[20];
    int speed;
    int direction; // 0 = stopped, 1 = forward, -1 = backward
} RCVehicle;

RCVehicle createVehicle(const char* name) {
    RCVehicle vehicle;
    strncpy(vehicle.name, name, sizeof(vehicle.name) - 1);
    vehicle.speed = 0;
    vehicle.direction = 0;
    return vehicle;
}

void displayStatus(RCVehicle* vehicle) {
    printf("Vehicle: %s\n", vehicle->name);
    printf("Speed: %d\n", vehicle->speed);
    printf("Direction: %s\n", (vehicle->direction == 1) ? "Forward" : (vehicle->direction == -1) ? "Backward" : "Stopped");
}

void changeSpeed(RCVehicle* vehicle, int change) {
    vehicle->speed += change;
    if (vehicle->speed > MAX_SPEED) {
        vehicle->speed = MAX_SPEED;
    } else if (vehicle->speed < MIN_SPEED) {
        vehicle->speed = MIN_SPEED;
    }
}

void changeDirection(RCVehicle* vehicle, int direction) {
    vehicle->direction = direction;
}

void rcControl(RCVehicle* vehicle) {
    char command[50];
    
    while (1) {
        displayStatus(vehicle);
        printf("Enter command (speed <value>, forward, backward, stop, exit): ");
        fgets(command, sizeof(command), stdin);

        if (strncmp(command, "speed", 5) == 0) {
            int value = atoi(command + 6);
            changeSpeed(vehicle, value);
        } else if (strncmp(command, "forward", 7) == 0) {
            changeDirection(vehicle, 1);
        } else if (strncmp(command, "backward", 8) == 0) {
            changeDirection(vehicle, -1);
        } else if (strncmp(command, "stop", 4) == 0) {
            changeDirection(vehicle, 0);
        } else if (strncmp(command, "exit", 4) == 0) {
            printf("Exiting simulation...\n");
            break;
        } else {
            printf("Invalid command!\n");
        }
        
        // Simulating movement
        if (vehicle->direction != 0) {
            printf("The vehicle is moving %s at speed %d.\n", 
                    vehicle->direction == 1 ? "forward" : "backward", vehicle->speed);
        } else {
            printf("The vehicle is not moving.\n");
        }
        
        // Pause for a moment to simulate real-time control
        sleep(1);
    }
}

int main() {
    RCVehicle myVehicle = createVehicle("RC Car");
    
    printf("Initialized Remote Control Vehicle Simulation.\n");
    rcControl(&myVehicle);
    
    return 0;
}