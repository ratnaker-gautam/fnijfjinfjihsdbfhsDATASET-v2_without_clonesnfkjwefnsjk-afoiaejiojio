//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_ACTION_LENGTH 50

typedef struct {
    char name[20];
    int altitude;
    bool camera_on;
} Drone;

void initializeDrone(Drone *drone, const char *name) {
    strcpy(drone->name, name);
    drone->altitude = 0;
    drone->camera_on = false;
}

void takeOff(Drone *drone) {
    drone->altitude += 10;
    printf("%s has taken off! Altitude: %d meters\n", drone->name, drone->altitude);
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude -= 10;
        printf("%s is landing! Altitude: %d meters\n", drone->name, drone->altitude);
    } else {
        printf("%s is already on the ground.\n", drone->name);
    }
}

void turnCameraOn(Drone *drone) {
    if (!drone->camera_on) {
        drone->camera_on = true;
        printf("%s's camera is now ON.\n", drone->name);
    } else {
        printf("%s's camera is already ON.\n", drone->name);
    }
}

void turnCameraOff(Drone *drone) {
    if (drone->camera_on) {
        drone->camera_on = false;
        printf("%s's camera is now OFF.\n", drone->name);
    } else {
        printf("%s's camera is already OFF.\n", drone->name);
    }
}

void displayStatus(Drone *drone) {
    printf("Drone: %s\n", drone->name);
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Camera: %s\n", drone->camera_on ? "ON" : "OFF");
}

void processCommand(Drone *drone, const char *command) {
    if (strcmp(command, "takeoff") == 0) {
        takeOff(drone);
    } else if (strcmp(command, "land") == 0) {
        land(drone);
    } else if (strcmp(command, "camera on") == 0) {
        turnCameraOn(drone);
    } else if (strcmp(command, "camera off") == 0) {
        turnCameraOff(drone);
    } else if (strcmp(command, "status") == 0) {
        displayStatus(drone);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

int main() {
    Drone myDrone;
    initializeDrone(&myDrone, "SkyExplorer");

    char command[MAX_COMMAND_LENGTH];

    printf("Drone Remote Control for %s\n", myDrone.name);
    printf("Commands: takeoff, land, camera on, camera off, status, exit\n");

    while (true) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character if present
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Exiting remote control for %s.\n", myDrone.name);
            break;
        }

        processCommand(&myDrone, command);
    }

    return 0;
}