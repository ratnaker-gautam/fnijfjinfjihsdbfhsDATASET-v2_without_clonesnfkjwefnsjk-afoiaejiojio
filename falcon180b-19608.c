//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

// Define the maximum number of drones that can be controlled
#define MAX_DRONES 10

// Define the structure for a drone
typedef struct {
    char name[20]; // Name of the drone
    int x; // X-coordinate of the drone
    int y; // Y-coordinate of the drone
    int speed; // Current speed of the drone
} drone_t;

// Initialize the drone fleet
drone_t drones[MAX_DRONES];

// Initialize the fleet to NULL
void init_drones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        strcpy(drones[i].name, "Drone ");
        sprintf(&drones[i].name[6], "%d", i + 1);
        drones[i].x = 0;
        drones[i].y = 0;
        drones[i].speed = 0;
    }
}

// Print the current state of the drone fleet
void print_drones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        printf("Drone %s: (%d, %d) Speed: %d\n", drones[i].name, drones[i].x, drones[i].y, drones[i].speed);
    }
}

// Move a drone in a given direction
void move_drone(drone_t* drone, char direction, int distance) {
    if (direction == 'U') {
        drone->y -= distance;
    } else if (direction == 'D') {
        drone->y += distance;
    } else if (direction == 'L') {
        drone->x -= distance;
    } else if (direction == 'R') {
        drone->x += distance;
    }
}

// Change the speed of a drone
void change_speed(drone_t* drone, int speed) {
    drone->speed = speed;
}

// Parse a command and execute it
void execute_command(char* command) {
    char* token = strtok(command, " ");
    if (token == NULL) {
        printf("Invalid command.\n");
        return;
    }

    drone_t* drone = NULL;
    for (int i = 0; i < MAX_DRONES; i++) {
        if (strcmp(token, drones[i].name) == 0) {
            drone = &drones[i];
            break;
        }
    }

    if (drone == NULL) {
        printf("Drone not found.\n");
        return;
    }

    token = strtok(NULL, " ");
    if (token == NULL) {
        printf("Invalid command.\n");
        return;
    }

    if (strcmp(token, "move") == 0) {
        char direction;
        int distance;
        sscanf(command, "move %c %d", &direction, &distance);
        move_drone(drone, direction, distance);
    } else if (strcmp(token, "speed") == 0) {
        int speed;
        sscanf(command, "speed %d", &speed);
        change_speed(drone, speed);
    } else {
        printf("Invalid command.\n");
    }
}

// Main function
int main() {
    init_drones();

    char command[100];
    while (true) {
        printf("Enter command: ");
        scanf("%s", command);
        execute_command(command);
        print_drones();
    }

    return 0;
}