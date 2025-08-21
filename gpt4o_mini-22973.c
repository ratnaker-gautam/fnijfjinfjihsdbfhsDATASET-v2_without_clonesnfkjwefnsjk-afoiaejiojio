//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define COMMAND_HISTORY_SIZE 10

typedef struct {
    float altitude;
    float x_position;
    float y_position;
    char status[20];
} Drone;

Drone drone;

void initialize_drone() {
    drone.altitude = 0.0;
    drone.x_position = 0.0;
    drone.y_position = 0.0;
    strcpy(drone.status, "on ground");
}

void takeoff() {
    if (drone.altitude > 0) {
        printf("Drone is already in the air.\n");
        return;
    }
    drone.altitude = 10.0; // Take off to 10 meters
    strcpy(drone.status, "in air");
    printf("Drone took off successfully. Altitude: %.2f meters.\n", drone.altitude);
}

void land() {
    if (drone.altitude <= 0) {
        printf("Drone is already on the ground.\n");
        return;
    }
    drone.altitude = 0.0;
    strcpy(drone.status, "on ground");
    printf("Drone has landed.\n");
}

void move(char* direction) {
    if (drone.altitude <= 0) {
        printf("Drone must be in the air to move.\n");
        return;
    }

    if (strcmp(direction, "forward") == 0) {
        drone.y_position += 1.0;
        printf("Drone moved forward. Current Position: (%.2f, %.2f)\n", drone.x_position, drone.y_position);
    } else if (strcmp(direction, "backward") == 0) {
        drone.y_position -= 1.0;
        printf("Drone moved backward. Current Position: (%.2f, %.2f)\n", drone.x_position, drone.y_position);
    } else if (strcmp(direction, "left") == 0) {
        drone.x_position -= 1.0;
        printf("Drone moved left. Current Position: (%.2f, %.2f)\n", drone.x_position, drone.y_position);
    } else if (strcmp(direction, "right") == 0) {
        drone.x_position += 1.0;
        printf("Drone moved right. Current Position: (%.2f, %.2f)\n", drone.x_position, drone.y_position);
    } else {
        printf("Invalid direction: %s. Use forward, backward, left, or right.\n", direction);
    }
}

void check_status() {
    printf("Drone Status: %s\n", drone.status);
    printf("Current Altitude: %.2f meters\n", drone.altitude);
    printf("Current Position: (%.2f, %.2f)\n", drone.x_position, drone.y_position);
}

void command_parser(char* command) {
    if (strcmp(command, "takeoff") == 0) {
        takeoff();
    } else if (strcmp(command, "land") == 0) {
        land();
    } else if (strncmp(command, "move ", 5) == 0) {
        move(command + 5);
    } else if (strcmp(command, "status") == 0) {
        check_status();
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    initialize_drone();
    
    char command[MAX_COMMAND_LENGTH];
    printf("Welcome to Drone Remote Control!\n");
    printf("Commands: takeoff, land, move <direction>, status\n");

    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            command[strcspn(command, "\n")] = 0; // Remove newline character
            command_parser(command);
        } else {
            printf("Error reading command.\n");
        }
    }
    
    return 0;
}