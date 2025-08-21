//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define DRONE_UP "UP"
#define DRONE_DOWN "DOWN"
#define DRONE_LEFT "LEFT"
#define DRONE_RIGHT "RIGHT"
#define DRONE_LAND "LAND"
#define DRONE_TAKEOFF "TAKEOFF"
#define DRONE_EXIT "EXIT"

typedef struct {
    int altitude;
    int position_x;
    int position_y;
} Drone;

void initialize_drone(Drone *drone) {
    drone->altitude = 0;
    drone->position_x = 0;
    drone->position_y = 0;
}

void takeoff(Drone *drone) {
    drone->altitude += 1;
    printf("Drone took off. Altitude: %d\n", drone->altitude);
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude = 0;
        printf("Drone landed. Altitude: %d\n", drone->altitude);
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void move_up(Drone *drone) {
    drone->altitude += 1;
    printf("Drone moved up. Altitude: %d\n", drone->altitude);
}

void move_down(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude -= 1;
        printf("Drone moved down. Altitude: %d\n", drone->altitude);
    } else {
        printf("Cannot move down. Drone is on the ground.\n");
    }
}

void move_left(Drone *drone) {
    drone->position_x -= 1;
    printf("Drone moved left. Position: (%d, %d)\n", drone->position_x, drone->position_y);
}

void move_right(Drone *drone) {
    drone->position_x += 1;
    printf("Drone moved right. Position: (%d, %d)\n", drone->position_x, drone->position_y);
}

void print_help() {
    printf("---- Drone Control Commands ----\n");
    printf("  %s - Take off the drone\n", DRONE_TAKEOFF);
    printf("  %s - Land the drone\n", DRONE_LAND);
    printf("  %s - Move the drone up\n", DRONE_UP);
    printf("  %s - Move the drone down\n", DRONE_DOWN);
    printf("  %s - Move the drone left\n", DRONE_LEFT);
    printf("  %s - Move the drone right\n", DRONE_RIGHT);
    printf("  %s - Exit the program\n", DRONE_EXIT);
    printf("--------------------------------\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    Drone my_drone;
    
    initialize_drone(&my_drone);
    print_help();

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove trailing newline

        if (strcmp(command, DRONE_TAKEOFF) == 0) {
            takeoff(&my_drone);
        } else if (strcmp(command, DRONE_LAND) == 0) {
            land(&my_drone);
        } else if (strcmp(command, DRONE_UP) == 0) {
            move_up(&my_drone);
        } else if (strcmp(command, DRONE_DOWN) == 0) {
            move_down(&my_drone);
        } else if (strcmp(command, DRONE_LEFT) == 0) {
            move_left(&my_drone);
        } else if (strcmp(command, DRONE_RIGHT) == 0) {
            move_right(&my_drone);
        } else if (strcmp(command, DRONE_EXIT) == 0) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}