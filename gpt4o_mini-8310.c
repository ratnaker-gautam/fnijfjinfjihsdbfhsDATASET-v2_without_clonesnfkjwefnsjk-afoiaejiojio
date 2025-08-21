//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 20

typedef struct {
    int x;
    int y;
    char direction; // 'N', 'E', 'S', 'W'
} Vehicle;

// Function to initialize the vehicle
void initializeVehicle(Vehicle *v) {
    v->x = 0;
    v->y = 0;
    v->direction = 'N'; // Start facing North
}

// Function to display the current position and direction of the vehicle
void displayStatus(Vehicle *v) {
    printf("Vehicle Position: (%d, %d), Facing: %c\n", v->x, v->y, v->direction);
}

// Function to move the vehicle based on direction
void move(Vehicle *v) {
    switch (v->direction) {
        case 'N':
            v->y++;
            break;
        case 'E':
            v->x++;
            break;
        case 'S':
            v->y--;
            break;
        case 'W':
            v->x--;
            break;
        default:
            printf("Unknown direction!\n");
            break;
    }
}

// Function to turn the vehicle
void turn(Vehicle *v, char turnDirection) {
    if (turnDirection == 'L') {
        switch (v->direction) {
            case 'N': v->direction = 'W'; break;
            case 'E': v->direction = 'N'; break;
            case 'S': v->direction = 'E'; break;
            case 'W': v->direction = 'S'; break;
        }
    } else if (turnDirection == 'R') {
        switch (v->direction) {
            case 'N': v->direction = 'E'; break;
            case 'E': v->direction = 'S'; break;
            case 'S': v->direction = 'W'; break;
            case 'W': v->direction = 'N'; break;
        }
    } else {
        printf("Invalid turn direction! Use 'L' for left or 'R' for right.\n");
    }
}

// Main function to run the simulation
int main() {
    Vehicle vehicle;
    initializeVehicle(&vehicle);
    
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to the Remote Control Vehicle Simulation!\n");
    printf("Commands:\n");
    printf("  F : Move Forward\n");
    printf("  B : Move Backward (Opposite direction)\n");
    printf("  L : Turn Left\n");
    printf("  R : Turn Right\n");
    printf("  Q : Quit Simulation\n");

    while (1) {
        displayStatus(&vehicle);
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "Q") == 0 || strcmp(command, "q") == 0) {
            printf("Exiting simulation. Final Position: ");
            displayStatus(&vehicle);
            break;
        } else if (strcmp(command, "F") == 0 || strcmp(command, "f") == 0) {
            move(&vehicle);
        } else if (strcmp(command, "B") == 0 || strcmp(command, "b") == 0) {
            // Move in the opposite direction
            switch (vehicle.direction) {
                case 'N': vehicle.y--; break;
                case 'E': vehicle.x--; break;
                case 'S': vehicle.y++; break;
                case 'W': vehicle.x++; break;
            }
        } else if (strcmp(command, "L") == 0 || strcmp(command, "l") == 0) {
            turn(&vehicle, 'L');
        } else if (strcmp(command, "R") == 0 || strcmp(command, "r") == 0) {
            turn(&vehicle, 'R');
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}