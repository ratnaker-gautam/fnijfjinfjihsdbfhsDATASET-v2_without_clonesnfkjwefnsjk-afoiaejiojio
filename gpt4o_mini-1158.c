//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_DRONE_NAME_LENGTH 20

typedef struct {
    char name[MAX_DRONE_NAME_LENGTH];
    int altitude;
    int speed;
    int battery;
    int isFlying;
} Drone;

void initializeDrone(Drone *drone, const char *name) {
    strncpy(drone->name, name, MAX_DRONE_NAME_LENGTH);
    drone->altitude = 0;
    drone->speed = 0;
    drone->battery = 100; // Battery percentage
    drone->isFlying = 0; // 0: landed, 1: flying
}

void takeOff(Drone *drone) {
    if (drone->isFlying) {
        printf("%s is already in the air!\n", drone->name);
    } else {
        drone->isFlying = 1;
        drone->altitude = 100; // Default altitude on takeoff
        printf("%s is taking off! Altitude: %d meters\n", drone->name, drone->altitude);
    }
}

void landDrone(Drone *drone) {
    if (!drone->isFlying) {
        printf("%s is already on the ground!\n", drone->name);
    } else {
        drone->altitude = 0;
        drone->isFlying = 0;
        printf("%s has landed safely.\n", drone->name);
    }
}

void increaseSpeed(Drone *drone, int increment) {
    if (drone->isFlying) {
        drone->speed += increment;
        printf("Speed increased to %d km/h.\n", drone->speed);
    } else {
        printf("%s is not flying. Cannot increase speed.\n", drone->name);
    }
}

void decreaseSpeed(Drone *drone, int decrement) {
    if (drone->isFlying && drone->speed >= decrement) {
        drone->speed -= decrement;
        printf("Speed decreased to %d km/h.\n", drone->speed);
    } else {
        printf("%s is not flying or speed is too low to decrease.\n", drone->name);
    }
}

void displayStatus(Drone *drone) {
    printf("Drone: %s\n", drone->name);
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Speed: %d km/h\n", drone->speed);
    printf("Battery: %d%%\n", drone->battery);
    printf("Status: %s\n", drone->isFlying ? "Flying" : "Landed");
}

void commandProcessor(Drone *drone) {
    char command[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter a command (takeoff, land, speed up <value>, speed down <value>, status, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff(drone);
        } else if (strcmp(command, "land") == 0) {
            landDrone(drone);
        } else if (strncmp(command, "speed up", 8) == 0) {
            int value = atoi(&command[9]);
            increaseSpeed(drone, value);
        } else if (strncmp(command, "speed down", 10) == 0) {
            int value = atoi(&command[11]);
            decreaseSpeed(drone, value);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting remote control. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Try again!\n");
        }

        // Simulating battery consumption
        if (drone->isFlying && drone->battery > 0) {
            drone->battery -= 1; // Decrease battery by 1% each command cycle
        } else if (drone->isFlying && drone->battery <= 0) {
            printf("Battery drained! %s will land automatically.\n", drone->name);
            landDrone(drone);
        }
        sleep(1); // Small pause between commands
    }
}

int main() {
    Drone myDrone;
    initializeDrone(&myDrone, "SkyExplorer");

    printf("Welcome to %s Remote Control!\n", myDrone.name);
    commandProcessor(&myDrone);

    return 0;
}