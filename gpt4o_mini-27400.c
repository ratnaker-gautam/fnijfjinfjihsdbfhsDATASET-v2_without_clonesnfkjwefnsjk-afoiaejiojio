//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

// Define the drone structure
typedef struct {
    int altitude;
    int x_position;
    int y_position;
    int is_flying;
} Drone;

// Function declarations
void takeoff(Drone *drone);
void land(Drone *drone);
void move(Drone *drone, const char *direction);
void status(const Drone *drone);
void execute_command(Drone *drone, const char *command);

int main() {
    Drone drone = {0, 0, 0, 0}; // Initialize drone state
    char command[MAX_COMMAND_LENGTH];

    printf("Welcome to Drone Remote Control System!\n");
    printf("Commands: takeoff, land, move <direction>, status, exit\n");

    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Remote Control System.\n");
            break;
        }

        execute_command(&drone, command);
    }

    return 0;
}

void execute_command(Drone *drone, const char *command) {
    if (strcmp(command, "takeoff") == 0) {
        takeoff(drone);
    } else if (strcmp(command, "land") == 0) {
        land(drone);
    } else if (strncmp(command, "move ", 5) == 0) {
        move(drone, command + 5);
    } else if (strcmp(command, "status") == 0) {
        status(drone);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void takeoff(Drone *drone) {
    if (drone->is_flying) {
        printf("Drone is already flying!\n");
    } else {
        drone->is_flying = 1;
        drone->altitude = 10; // Takeoff to 10 meters
        printf("Drone has taken off at an altitude of %d meters.\n", drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->is_flying) {
        drone->is_flying = 0;
        drone->altitude = 0; // Landing
        drone->x_position = 0; // Reset position
        drone->y_position = 0; // Reset position
        printf("Drone has landed safely.\n");
    } else {
        printf("Drone is already on the ground!\n");
    }
}

void move(Drone *drone, const char *direction) {
    if (!drone->is_flying) {
        printf("Drone must be flying to move!\n");
        return;
    }

    if (strcmp(direction, "up") == 0) {
        drone->altitude += 5;
        printf("Drone moved up. Current altitude: %d meters.\n", drone->altitude);
    } else if (strcmp(direction, "down") == 0) {
        drone->altitude -= 5;
        if (drone->altitude < 0) drone->altitude = 0;
        printf("Drone moved down. Current altitude: %d meters.\n", drone->altitude);
    } else if (strcmp(direction, "forward") == 0) {
        drone->y_position += 1;
        printf("Drone moved forward. Current position: (%d, %d).\n", drone->x_position, drone->y_position);
    } else if (strcmp(direction, "backward") == 0) {
        drone->y_position -= 1;
        printf("Drone moved backward. Current position: (%d, %d).\n", drone->x_position, drone->y_position);
    } else if (strcmp(direction, "left") == 0) {
        drone->x_position -= 1;
        printf("Drone moved left. Current position: (%d, %d).\n", drone->x_position, drone->y_position);
    } else if (strcmp(direction, "right") == 0) {
        drone->x_position += 1;
        printf("Drone moved right. Current position: (%d, %d).\n", drone->x_position, drone->y_position);
    } else {
        printf("Invalid move direction: %s\n", direction);
    }
}

void status(const Drone *drone) {
    printf("Drone status:\n");
    printf("  Flying: %s\n", drone->is_flying ? "Yes" : "No");
    printf("  Altitude: %d meters\n", drone->altitude);
    printf("  Position: (%d, %d)\n", drone->x_position, drone->y_position);
}