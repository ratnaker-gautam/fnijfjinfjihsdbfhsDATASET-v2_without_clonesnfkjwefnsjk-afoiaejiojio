//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define MAX_NAME_LENGTH 50

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP
} Direction;

typedef struct {
    char name[MAX_NAME_LENGTH];
    int speed;
    Direction direction;
} Vehicle;

void initializeVehicle(Vehicle *vehicle, const char *name) {
    strncpy(vehicle->name, name, MAX_NAME_LENGTH);
    vehicle->speed = 0;
    vehicle->direction = STOP;
}

void setSpeed(Vehicle *vehicle, int speed) {
    if (speed < 0) {
        printf("Speed cannot be negative!\n");
        return;
    }
    vehicle->speed = speed;
    printf("%s is now moving at %d units of speed.\n", vehicle->name, vehicle->speed);
}

void changeDirection(Vehicle *vehicle, Direction dir) {
    vehicle->direction = dir;
    const char *directionNames[] = { "FORWARD", "BACKWARD", "LEFT", "RIGHT", "STOP" };
    printf("%s is now moving %s.\n", vehicle->name, directionNames[dir]);
}

void stopVehicle(Vehicle *vehicle) {
    vehicle->speed = 0;
    vehicle->direction = STOP;
    printf("%s has stopped moving.\n", vehicle->name);
}

void displayVehicleStatus(const Vehicle *vehicle) {
    const char *directionNames[] = { "FORWARD", "BACKWARD", "LEFT", "RIGHT", "STOP" };
    
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Current Direction: %s\n", directionNames[vehicle->direction]);
}

void runSimulation(Vehicle *vehicles, int count) {
    char command[100];
    
    while (1) {
        printf("\nEnter command (status, move, stop, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "status") == 0) {
            for (int i = 0; i < count; i++) {
                displayVehicleStatus(&vehicles[i]);
            }
        } else if (strcmp(command, "move") == 0) {
            char name[MAX_NAME_LENGTH];
            int speed, direction;
            printf("Enter vehicle name, speed, and direction (0=FORWARD, 1=BACKWARD, 2=LEFT, 3=RIGHT): ");
            scanf("%s %d %d", name, &speed, &direction);
            getchar(); // Clear the newline character from input buffer

            for (int i = 0; i < count; i++) {
                if (strcmp(vehicles[i].name, name) == 0) {
                    setSpeed(&vehicles[i], speed);
                    changeDirection(&vehicles[i], (Direction)direction);
                    break;
                }
            }
        } else if (strcmp(command, "stop") == 0) {
            char name[MAX_NAME_LENGTH];
            printf("Enter vehicle name to stop: ");
            scanf("%s", name);
            getchar(); // Clear the newline character from input buffer
            
            for (int i = 0; i < count; i++) {
                if (strcmp(vehicles[i].name, name) == 0) {
                    stopVehicle(&vehicles[i]);
                    break;
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
}

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    
    int vehicleCount = 0;
    initializeVehicle(&vehicles[vehicleCount++], "Car A");
    initializeVehicle(&vehicles[vehicleCount++], "Car B");
    initializeVehicle(&vehicles[vehicleCount++], "Truck A");
    initializeVehicle(&vehicles[vehicleCount++], "Bike A");

    runSimulation(vehicles, vehicleCount);

    return 0;
}