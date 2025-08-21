//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 50

typedef struct {
    float altitude;
    float speed;
    char direction[10];
} Drone;

void init_drone(Drone *drone) {
    drone->altitude = 0.0;
    drone->speed = 0.0;
    strcpy(drone->direction, "hovering");
}

void take_off(Drone *drone) {
    drone->altitude += 10.0;
    drone->speed = 0.0;
    strcpy(drone->direction, "ascending");
    printf("Drone Taking Off! Altitude: %.2f m\n", drone->altitude);
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude -= 10.0;
        if (drone->altitude < 0) drone->altitude = 0.0;
        strcpy(drone->direction, "descending");
        printf("Drone Landing! Altitude: %.2f m\n", drone->altitude);
    } else {
        printf("Drone is already on the ground!\n");
    }
}

void fly(Drone *drone, const char *dir) {
    if (drone->altitude > 0) {
        strcpy(drone->direction, dir);
        drone->speed = 5.0; // Set a constant speed for simplicity
        printf("Drone flying %s at speed: %.2f m/s\n", dir, drone->speed);
    } else {
        printf("Drone must take off first!\n");
    }
}

void stop(Drone *drone) {
    drone->speed = 0.0;
    printf("Drone stopped flying.\n");
}

void status(const Drone *drone) {
    printf("Drone Status: \n");
    printf("Altitude: %.2f m\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
    printf("Direction: %s\n", drone->direction);
}

int main() {
    Drone my_drone;
    char command[MAX_COMMAND_LENGTH];

    init_drone(&my_drone);

    printf("=== Welcome to Drone Control Interface ===\n");

    while (1) {
        printf("Enter command (takeoff, land, fly [direction], stop, status, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            take_off(&my_drone);
        } else if (strcmp(command, "land") == 0) {
            land(&my_drone);
        } else if (strcmp(command, "stop") == 0) {
            stop(&my_drone);
        } else if (strncmp(command, "fly", 3) == 0) {
            char direction[10];
            sscanf(command, "fly %s", direction);
            fly(&my_drone, direction);
        } else if (strcmp(command, "status") == 0) {
            status(&my_drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Drone Control Interface...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
        sleep(1); // Simulate a delay between commands
    }

    return 0;
}