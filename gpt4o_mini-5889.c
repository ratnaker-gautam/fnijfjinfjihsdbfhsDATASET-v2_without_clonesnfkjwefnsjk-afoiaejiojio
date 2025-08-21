//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

typedef enum {
    STOP,
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    int x; // Current x position
    int y; // Current y position
    Direction direction; // Current direction
} RC_Vehicle;

void initializeVehicle(RC_Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    vehicle->direction = STOP;
}

void displayStatus(const RC_Vehicle *vehicle) {
    const char *dir_str[] = {"STOPPED", "FORWARD", "BACKWARD", "LEFT", "RIGHT"};
    printf("Vehicle Position: (%d, %d) Direction: %s\n",
           vehicle->x, vehicle->y, dir_str[vehicle->direction]);
}

void moveVehicle(RC_Vehicle *vehicle) {
    switch (vehicle->direction) {
        case FORWARD:
            vehicle->y += 1;
            break;
        case BACKWARD:
            vehicle->y -= 1;
            break;
        case LEFT:
            vehicle->x -= 1;
            break;
        case RIGHT:
            vehicle->x += 1;
            break;
        case STOP:
        default:
            break;
    }
}

void changeDirection(RC_Vehicle *vehicle, Direction new_direction) {
    vehicle->direction = new_direction;
}

void handleCommand(RC_Vehicle *vehicle, const char *command) {
    if (strcmp(command, "forward") == 0) {
        changeDirection(vehicle, FORWARD);
    } else if (strcmp(command, "backward") == 0) {
        changeDirection(vehicle, BACKWARD);
    } else if (strcmp(command, "left") == 0) {
        changeDirection(vehicle, LEFT);
    } else if (strcmp(command, "right") == 0) {
        changeDirection(vehicle, RIGHT);
    } else if (strcmp(command, "stop") == 0) {
        changeDirection(vehicle, STOP);
    } else {
        printf("Unknown command: %s\n", command);
        return;
    }
    
    moveVehicle(vehicle);
}

int main() {
    RC_Vehicle vehicle;
    char command[100];

    initializeVehicle(&vehicle);

    printf("Remote Control Vehicle Simulation\n");
    printf("Enter commands: forward, backward, left, right, stop or 'exit' to quit.\n");

    while (1) {
        displayStatus(&vehicle);
        printf("Command: ");
        fgets(command, sizeof(command), stdin);
        
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation.\n");
            break;
        }

        handleCommand(&vehicle, command);
        sleep(1); // Delay for a second
    }

    return 0;
}