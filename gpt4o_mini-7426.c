//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50

typedef struct {
    int x;
    int y;
    char direction[10];
} RC_Vehicle;

void initialize_vehicle(RC_Vehicle *vehicle) {
    vehicle->x = 0;
    vehicle->y = 0;
    strcpy(vehicle->direction, "north");
    printf("Vehicle Initialized at position (%d, %d) facing %s.\n", vehicle->x, vehicle->y, vehicle->direction);
}

void move_forward(RC_Vehicle *vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) vehicle->y++;
    else if (strcmp(vehicle->direction, "south") == 0) vehicle->y--;
    else if (strcmp(vehicle->direction, "east") == 0) vehicle->x++;
    else if (strcmp(vehicle->direction, "west") == 0) vehicle->x--;
    
    printf("Moving forward to position (%d, %d).\n", vehicle->x, vehicle->y);
}

void move_backward(RC_Vehicle *vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) vehicle->y--;
    else if (strcmp(vehicle->direction, "south") == 0) vehicle->y++;
    else if (strcmp(vehicle->direction, "east") == 0) vehicle->x--;
    else if (strcmp(vehicle->direction, "west") == 0) vehicle->x++;
    
    printf("Moving backward to position (%d, %d).\n", vehicle->x, vehicle->y);
}

void turn_left(RC_Vehicle *vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) strcpy(vehicle->direction, "west");
    else if (strcmp(vehicle->direction, "west") == 0) strcpy(vehicle->direction, "south");
    else if (strcmp(vehicle->direction, "south") == 0) strcpy(vehicle->direction, "east");
    else if (strcmp(vehicle->direction, "east") == 0) strcpy(vehicle->direction, "north");
    
    printf("Turning left. Now facing %s.\n", vehicle->direction);
}

void turn_right(RC_Vehicle *vehicle) {
    if (strcmp(vehicle->direction, "north") == 0) strcpy(vehicle->direction, "east");
    else if (strcmp(vehicle->direction, "east") == 0) strcpy(vehicle->direction, "south");
    else if (strcmp(vehicle->direction, "south") == 0) strcpy(vehicle->direction, "west");
    else if (strcmp(vehicle->direction, "west") == 0) strcpy(vehicle->direction, "north");
    
    printf("Turning right. Now facing %s.\n", vehicle->direction);
}

void stop_vehicle(RC_Vehicle *vehicle) {
    printf("The vehicle is stopped at position (%d, %d) facing %s.\n", vehicle->x, vehicle->y, vehicle->direction);
}

int main() {
    RC_Vehicle myVehicle;
    char command[MAX_COMMAND_LENGTH];

    initialize_vehicle(&myVehicle);

    while (1) {
        printf("Enter command (forward, backward, left, right, stop or exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove the newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation. Goodbye!\n");
            break;
        } else if (strcmp(command, "forward") == 0) {
            move_forward(&myVehicle);
        } else if (strcmp(command, "backward") == 0) {
            move_backward(&myVehicle);
        } else if (strcmp(command, "left") == 0) {
            turn_left(&myVehicle);
        } else if (strcmp(command, "right") == 0) {
            turn_right(&myVehicle);
        } else if (strcmp(command, "stop") == 0) {
            stop_vehicle(&myVehicle);
        } else {
            printf("Unknown command: %s. Please try again.\n", command);
        }

        sleep(1); // Adding sleep for better simulated interaction
    }

    return 0;
}