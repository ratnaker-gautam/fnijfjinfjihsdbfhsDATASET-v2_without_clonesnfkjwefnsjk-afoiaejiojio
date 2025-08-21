//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[30];
    int altitude; // in meters
    int position_x; // x-coordinate
    int position_y; // y-coordinate
    int battery_level; // in percentage
    int isFlying; // status flag
} Drone;

void initializeDrone(Drone *drone, const char *name) {
    strcpy(drone->name, name);
    drone->altitude = 0;
    drone->position_x = 0;
    drone->position_y = 0;
    drone->battery_level = 100; // fully charged
    drone->isFlying = 0; // not flying
}

void takeOff(Drone *drone) {
    if (drone->battery_level <= 0) {
        printf("Battery empty. Please recharge before taking off.\n");
        return;
    }
    drone->isFlying = 1;
    drone->altitude = 10; // Takeoff to 10 meters
    drone->battery_level -= 10; // Consumes 10% battery on takeoff
    printf("%s has taken off to an altitude of %d meters.\n", drone->name, drone->altitude);
}

void land(Drone *drone) {
    if (!drone->isFlying) {
        printf("%s is already on the ground.\n", drone->name);
        return;
    }
    drone->altitude = 0;
    drone->isFlying = 0;
    printf("%s has landed safely.\n", drone->name);
}

void moveDrone(Drone *drone, const char *direction) {
    if (!drone->isFlying) {
        printf("You need to take off before moving.\n");
        return;
    }
    if (strcmp(direction, "forward") == 0) {
        drone->position_y += 1;
    } else if (strcmp(direction, "backward") == 0) {
        drone->position_y -= 1;
    } else if (strcmp(direction, "left") == 0) {
        drone->position_x -= 1;
    } else if (strcmp(direction, "right") == 0) {
        drone->position_x += 1;
    } else {
        printf("Invalid direction. Use forward, backward, left, or right.\n");
        return;
    }

    drone->battery_level -= 5; // Consumes 5% battery on movement
    printf("%s has moved %s. Current position: (%d, %d).\n", drone->name, direction, drone->position_x, drone->position_y);
}

void checkStatus(const Drone *drone) {
    printf("Drone Name: %s\n", drone->name);
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Position: (%d, %d)\n", drone->position_x, drone->position_y);
    printf("Battery Level: %d%%\n", drone->battery_level);
    printf("Flight Status: %s\n", drone->isFlying ? "Flying" : "Grounded");
}

int main() {
    Drone myDrone;
    char command[20];
    char direction[20];

    initializeDrone(&myDrone, "Sky Explorer");

    printf("Welcome to the Drone Remote Control System.\n");
    printf("Commands:\n");
    printf("1. takeoff\n");
    printf("2. land\n");
    printf("3. move <direction> (forward, backward, left, right)\n");
    printf("4. status\n");
    printf("5. exit\n");

    do {
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strcmp(command, "move") == 0) {
            printf("Enter direction: ");
            scanf("%s", direction);
            moveDrone(&myDrone, direction);
        } else if (strcmp(command, "status") == 0) {
            checkStatus(&myDrone);
        } else if (strcmp(command, "exit") != 0) {
            printf("Unknown command: %s\n", command);
        }
    } while (strcmp(command, "exit") != 0);

    printf("Exiting Drone Remote Control System. Safe flying!\n");

    return 0;
}