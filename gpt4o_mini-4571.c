//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_COMMAND_LENGTH 100
#define FLY_UP "fly_up"
#define FLY_DOWN "fly_down"
#define TURN_LEFT "turn_left"
#define TURN_RIGHT "turn_right"
#define FORWARD "forward"
#define BACKWARD "backward"
#define LAND "land"
#define TAKEOFF "takeoff"

typedef struct {
    float altitude;
    float angle;
    float distance;
    bool isFlying;
} Drone;

void initializeDrone(Drone *drone) {
    drone->altitude = 0.0;
    drone->angle = 0.0;
    drone->distance = 0.0;
    drone->isFlying = false;
    printf("Drone initialized.\n");
}

void takeOff(Drone *drone) {
    if (!drone->isFlying) {
        drone->altitude = 1.0;
        drone->isFlying = true;
        printf("Drone has taken off! Altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Drone already in the air!\n");
    }
}

void land(Drone *drone) {
    if (drone->isFlying) {
        drone->altitude = 0.0;
        drone->isFlying = false;
        printf("Drone has landed.\n");
    } else {
        printf("Drone is already on the ground.\n");
    }
}

void flyUp(Drone *drone) {
    if (drone->isFlying) {
        drone->altitude += 1.0;
        printf("Drone flying up! Altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Cannot fly up: The drone is not in the air.\n");
    }
}

void flyDown(Drone *drone) {
    if (drone->isFlying && drone->altitude > 0) {
        drone->altitude -= 1.0;
        printf("Drone flying down! Altitude: %.2f meters\n", drone->altitude);
    } else {
        printf("Cannot fly down: The drone is either on the ground or too low.\n");
    }
}

void turnLeft(Drone *drone) {
    if (drone->isFlying) {
        drone->angle -= 15.0;
        printf("Drone turned left! Current angle: %.2f degrees\n", drone->angle);
    } else {
        printf("Cannot turn left: The drone is not in the air.\n");
    }
}

void turnRight(Drone *drone) {
    if (drone->isFlying) {
        drone->angle += 15.0;
        printf("Drone turned right! Current angle: %.2f degrees\n", drone->angle);
    } else {
        printf("Cannot turn right: The drone is not in the air.\n");
    }
}

void moveForward(Drone *drone) {
    if (drone->isFlying) {
        drone->distance += 1.0;
        printf("Drone moving forward! Distance traveled: %.2f meters\n", drone->distance);
    } else {
        printf("Cannot move forward: The drone is not in the air.\n");
    }
}

void moveBackward(Drone *drone) {
    if (drone->isFlying) {
        if (drone->distance > 0) {
            drone->distance -= 1.0;
            printf("Drone moving backward! Distance left: %.2f meters\n", drone->distance);
        } else {
            printf("Cannot move backward: Drone is at the starting point.\n");
        }
    } else {
        printf("Cannot move backward: The drone is not in the air.\n");
    }
}

void displayStatus(Drone *drone) {
    printf("\n--- Drone Status ---\n");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Angle: %.2f degrees\n", drone->angle);
    printf("Distance: %.2f meters\n", drone->distance);
    printf("Status: %s\n", drone->isFlying ? "In the air" : "On the ground");
    printf("---------------------\n");
}

int main() {
    Drone myDrone;
    char command[MAX_COMMAND_LENGTH];

    initializeDrone(&myDrone);

    printf("Welcome to the Drone Remote Control Program!\n");
    printf("Available commands: takeoff, land, fly_up, fly_down, turn_left, turn_right, forward, backward, status, exit\n");

    while (true) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, TAKEOFF) == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, LAND) == 0) {
            land(&myDrone);
        } else if (strcmp(command, FLY_UP) == 0) {
            flyUp(&myDrone);
        } else if (strcmp(command, FLY_DOWN) == 0) {
            flyDown(&myDrone);
        } else if (strcmp(command, TURN_LEFT) == 0) {
            turnLeft(&myDrone);
        } else if (strcmp(command, TURN_RIGHT) == 0) {
            turnRight(&myDrone);
        } else if (strcmp(command, FORWARD) == 0) {
            moveForward(&myDrone);
        } else if (strcmp(command, BACKWARD) == 0) {
            moveBackward(&myDrone);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }

        sleep(1); // Delay to simulate drone response time
    }

    return 0;
}