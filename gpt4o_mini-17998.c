//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VEHICLES 10
#define MAX_COMMAND_LENGTH 100

typedef enum {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    STOP,
    STATUS,
    QUIT,
    INVALID
} Command;

typedef struct {
    char name[30];
    int speed;
    int direction; // 0-360 degrees
    int isMoving;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

void addVehicle(const char* name) {
    if (vehicleCount < MAX_VEHICLES) {
        strncpy(vehicles[vehicleCount].name, name, sizeof(vehicles[vehicleCount].name) - 1);
        vehicles[vehicleCount].speed = 0;
        vehicles[vehicleCount].direction = 0;
        vehicles[vehicleCount].isMoving = 0;
        vehicleCount++;
        printf("Vehicle %s added.\n", name);
    } else {
        printf("Maximum vehicle limit reached.\n");
    }
}

void setSpeed(int index, int speed) {
    if (index >= 0 && index < vehicleCount) {
        vehicles[index].speed = speed;
        printf("%s speed set to %d.\n", vehicles[index].name, speed);
    }
}

void moveVehicle(int index, Command cmd) {
    if (index >= 0 && index < vehicleCount) {
        switch (cmd) {
            case FORWARD:
                vehicles[index].isMoving = 1;
                vehicles[index].direction = 0; // Facing "forward"
                printf("%s is moving forward at speed %d.\n", vehicles[index].name, vehicles[index].speed);
                break;
            case BACKWARD:
                vehicles[index].isMoving = 1;
                vehicles[index].direction = 180; // Facing "backward"
                printf("%s is moving backward at speed %d.\n", vehicles[index].name, vehicles[index].speed);
                break;
            case LEFT:
                vehicles[index].direction = (vehicles[index].direction - 90 + 360) % 360;
                printf("%s is turning left. New direction: %d degrees.\n", vehicles[index].name, vehicles[index].direction);
                break;
            case RIGHT:
                vehicles[index].direction = (vehicles[index].direction + 90) % 360;
                printf("%s is turning right. New direction: %d degrees.\n", vehicles[index].name, vehicles[index].direction);
                break;
            case STOP:
                vehicles[index].isMoving = 0;
                printf("%s has stopped.\n", vehicles[index].name);
                break;
            default:
                break;
        }
    }
}

void displayStatus(int index) {
    if (index >= 0 && index < vehicleCount) {
        Vehicle v = vehicles[index];
        printf("Status of %s:\n", v.name);
        printf("  Speed: %d\n", v.speed);
        printf("  Direction: %d\n", v.direction);
        printf("  Moving: %s\n", v.isMoving ? "Yes" : "No");
    }
}

Command parseCommand(const char* command) {
    if (strcmp(command, "forward") == 0)
        return FORWARD;
    if (strcmp(command, "backward") == 0)
        return BACKWARD;
    if (strcmp(command, "left") == 0)
        return LEFT;
    if (strcmp(command, "right") == 0)
        return RIGHT;
    if (strcmp(command, "stop") == 0)
        return STOP;
    if (strcmp(command, "status") == 0)
        return STATUS;
    if (strcmp(command, "quit") == 0)
        return QUIT;
    return INVALID;
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    int currentVehicleIndex = 0;

    // Adding example vehicles
    addVehicle("Car");
    addVehicle("Truck");
    addVehicle("Boat");

    while (1) {
        printf("\nEnter command (forward, backward, left, right, stop, status, quit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Strip newline

        Command cmd = parseCommand(command);
        switch (cmd) {
            case FORWARD:
            case BACKWARD:
            case LEFT:
            case RIGHT:
                moveVehicle(currentVehicleIndex, cmd);
                break;
            case STOP:
                moveVehicle(currentVehicleIndex, STOP);
                break;
            case STATUS:
                displayStatus(currentVehicleIndex);
                break;
            case QUIT:
                printf("Exiting simulation.\n");
                exit(0);
                break;
            case INVALID:
                printf("Invalid command.\n");
                break;
            default:
                break;
        }
    }

    return 0;
}