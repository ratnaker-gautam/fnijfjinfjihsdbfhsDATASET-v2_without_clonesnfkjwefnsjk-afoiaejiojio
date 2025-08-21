//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 50
#define MAX_DRONES 10

typedef struct {
    int id;
    char name[30];
    bool isFlying;
    float altitude;
} Drone;

Drone drones[MAX_DRONES];
int droneCount = 0;

void initializeDrones() {
    for (int i = 0; i < MAX_DRONES; i++) {
        drones[i].id = i;
        snprintf(drones[i].name, sizeof(drones[i].name), "Drone%d", i + 1);
        drones[i].isFlying = false;
        drones[i].altitude = 0.0;
    }
    droneCount = MAX_DRONES;
}

void takeOff(Drone* drone) {
    if (!drone->isFlying) {
        drone->isFlying = true;
        drone->altitude = 5.0; // Set initial altitude
        printf("%s is taking off. Altitude: %.2f meters\n", drone->name, drone->altitude);
    } else {
        printf("%s is already flying!\n", drone->name);
    }
}

void land(Drone* drone) {
    if (drone->isFlying) {
        drone->isFlying = false;
        drone->altitude = 0.0;
        printf("%s is landing.\n", drone->name);
    } else {
        printf("%s is already on the ground!\n", drone->name);
    }
}

void move(Drone* drone, float dx, float dy) {
    if (drone->isFlying) {
        printf("%s is moving to (%.2f, %.2f)\n", drone->name, dx, dy);
    } else {
        printf("%s cannot move, it is on the ground!\n", drone->name);
    }
}

void status(const Drone* drone) {
    printf("Status of %s:\n", drone->name);
    printf("  Flying: %s\n", drone->isFlying ? "Yes" : "No");
    printf("  Altitude: %.2f meters\n", drone->altitude);
}

void showMenu() {
    printf("\nDrone Remote Control Menu:\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move\n");
    printf("4. Status\n");
    printf("5. Exit\n");
    printf("Choose a command: ");
}

int main() {
    initializeDrones();
    int droneId;
    char command[MAX_COMMAND_LENGTH];

    while (true) {
        printf("\nSelect a Drone (0 to %d): ", droneCount - 1);
        scanf("%d", &droneId);
        if (droneId < 0 || droneId >= droneCount) {
            printf("Invalid drone selected. Please try again.\n");
            continue;
        }

        while (true) {
            showMenu();
            scanf("%s", command);

            if (strcmp(command, "1") == 0) {
                takeOff(&drones[droneId]);
            } else if (strcmp(command, "2") == 0) {
                land(&drones[droneId]);
            } else if (strcmp(command, "3") == 0) {
                float dx, dy;
                printf("Enter move coordinates (dx dy): ");
                scanf("%f %f", &dx, &dy);
                move(&drones[droneId], dx, dy);
            } else if (strcmp(command, "4") == 0) {
                status(&drones[droneId]);
            } else if (strcmp(command, "5") == 0) {
                printf("Exiting control for %s.\n", drones[droneId].name);
                break; // Exit to select a new drone
            } else {
                printf("Invalid command! Please try again.\n");
            }
        }
    }

    return 0;
}