//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LEN 20

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    char name[MAX_NAME_LEN];
    int speed;
    Direction direction;
} RC_Vehicle;

void initializeVehicle(RC_Vehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, MAX_NAME_LEN);
    vehicle->speed = 0;
    vehicle->direction = STOP;
}

void setSpeed(RC_Vehicle *vehicle, int speed) {
    vehicle->speed = speed > 100 ? 100 : (speed < 0 ? 0 : speed);
    printf("%s is moving at speed %d\n", vehicle->name, vehicle->speed);
}

void changeDirection(RC_Vehicle *vehicle, Direction direction) {
    vehicle->direction = direction;
    const char *dirStr = direction == FORWARD ? "Forward" :
                         direction == BACKWARD ? "Backward" :
                         direction == LEFT ? "Left" :
                         direction == RIGHT ? "Right" : "Stopped";
    printf("%s is moving %s\n", vehicle->name, dirStr);
}

void stopVehicle(RC_Vehicle *vehicle) {
    vehicle->speed = 0;
    vehicle->direction = STOP;
    printf("%s has stopped\n", vehicle->name);
}

void displayVehicleStatus(const RC_Vehicle *vehicle) {
    printf("Vehicle: %s | Speed: %d | Direction: %d\n", vehicle->name, vehicle->speed, vehicle->direction);
}

void runVehicleSimulation(RC_Vehicle *vehicles, int n) {
    char command[50];
    int vehicleIndex;

    while (1) {
        printf("Enter command (show/exit): ");
        scanf("%s", command);

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation...\n");
            break;
        }
        
        if (strcmp(command, "show") == 0) {
            for (int i = 0; i < n; i++) {
                displayVehicleStatus(&vehicles[i]);
            }
            continue;
        }

        printf("Select vehicle number (0 to %d): ", n - 1);
        scanf("%d", &vehicleIndex);
        if (vehicleIndex < 0 || vehicleIndex >= n) {
            printf("Invalid vehicle number.\n");
            continue;
        }

        printf("Enter speed (0-100): ");
        int speed;
        scanf("%d", &speed);
        setSpeed(&vehicles[vehicleIndex], speed);

        printf("Enter direction (0: FORWARD, 1: BACKWARD, 2: LEFT, 3: RIGHT, 4: STOP): ");
        int dir;
        scanf("%d", &dir);
        if (dir < 0 || dir > 4) {
            printf("Invalid direction.\n");
            continue;
        }
        changeDirection(&vehicles[vehicleIndex], (Direction)dir);
    }
}

int main() {
    RC_Vehicle vehicles[MAX_VEHICLES];
    initializeVehicle(&vehicles[0], "Car 1");
    initializeVehicle(&vehicles[1], "Truck 1");
    initializeVehicle(&vehicles[2], "Bike 1");
    
    printf("Welcome to RC Vehicle Simulation!\n");
    runVehicleSimulation(vehicles, 3);
    
    return 0;
}