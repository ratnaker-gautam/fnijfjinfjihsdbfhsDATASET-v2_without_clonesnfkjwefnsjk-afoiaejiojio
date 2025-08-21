//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50

typedef enum {FORWARD, BACKWARD, LEFT, RIGHT, STOP, INVALID} Command;

typedef struct {
    char name[30];
    int position; // Position along a single dimension for simplicity
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle, const char* name) {
    strcpy(vehicle->name, name);
    vehicle->position = 0; // Start at position 0
}

Command parseCommand(const char* cmd) {
    if (strcmp(cmd, "forward") == 0) return FORWARD;
    if (strcmp(cmd, "backward") == 0) return BACKWARD;
    if (strcmp(cmd, "left") == 0) return LEFT;
    if (strcmp(cmd, "right") == 0) return RIGHT;
    if (strcmp(cmd, "stop") == 0) return STOP;
    return INVALID;
}

void moveVehicle(RCVehicle *vehicle, Command cmd) {
    switch(cmd) {
        case FORWARD:
            vehicle->position++;
            printf("%s moved forward to position %d.\n", vehicle->name, vehicle->position);
            break;
        case BACKWARD:
            vehicle->position--;
            printf("%s moved backward to position %d.\n", vehicle->name, vehicle->position);
            break;
        case LEFT:
            printf("%s turned left!\n", vehicle->name);
            // Logic for left turn, sample output
            break;
        case RIGHT:
            printf("%s turned right!\n", vehicle->name);
            // Logic for right turn, sample output
            break;
        case STOP:
            printf("%s has stopped.\n", vehicle->name);
            break;
        case INVALID:
        default:
            printf("Invalid command! Please enter 'forward', 'backward', 'left', 'right', or 'stop'.\n");
            break;
    }
}

int main() {
    RCVehicle myCar;
    char command[MAX_COMMAND_LENGTH];

    initializeVehicle(&myCar, "Rover");

    printf("Welcome to the RC Vehicle Simulator!\n");
    printf("Control your vehicle: 'forward', 'backward', 'left', 'right', 'stop'.\n");
    
    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        Command cmd = parseCommand(command);

        if (cmd == INVALID) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        }

        moveVehicle(&myCar, cmd);
    }

    return 0;
}