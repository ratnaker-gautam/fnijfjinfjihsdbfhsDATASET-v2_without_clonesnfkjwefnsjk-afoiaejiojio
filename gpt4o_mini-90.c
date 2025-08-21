//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define FLY_UP 'W'
#define FLY_DOWN 'S'
#define TURN_LEFT 'A'
#define TURN_RIGHT 'D'
#define START 'R'
#define LAND 'L'
#define STOP 'X'

typedef struct {
    float altitude;
    float direction; // in degrees
    int isFlying;
} Drone;

void initializeDrone(Drone *drone) {
    drone->altitude = 0.0;
    drone->direction = 0.0; // facing north
    drone->isFlying = 0;
    printf("Drone initialized.\n");
}

void flyUp(Drone *drone) {
    if (drone->isFlying) {
        drone->altitude += 1.0;
        printf("Flying up. Current altitude: %.2f m\n", drone->altitude);
    } else {
        printf("Drone is not flying. Please start the drone.\n");
    }
}

void flyDown(Drone *drone) {
    if (drone->isFlying) {
        if (drone->altitude > 0) {
            drone->altitude -= 1.0;
            printf("Flying down. Current altitude: %.2f m\n", drone->altitude);
        } else {
            printf("Drone is already at ground level.\n");
        }
    } else {
        printf("Drone is not flying. Please start the drone.\n");
    }
}

void turnLeft(Drone *drone) {
    if (drone->isFlying) {
        drone->direction -= 15.0;
        if (drone->direction < 0) drone->direction += 360;
        printf("Turning left. Current direction: %.2f degrees\n", drone->direction);
    } else {
        printf("Drone is not flying. Please start the drone.\n");
    }
}

void turnRight(Drone *drone) {
    if (drone->isFlying) {
        drone->direction += 15.0;
        if (drone->direction >= 360) drone->direction -= 360;
        printf("Turning right. Current direction: %.2f degrees\n", drone->direction);
    } else {
        printf("Drone is not flying. Please start the drone.\n");
    }
}

void startDrone(Drone *drone) {
    if (!drone->isFlying) {
        drone->isFlying = 1;
        printf("Drone started.\n");
    } else {
        printf("Drone is already flying.\n");
    }
}

void landDrone(Drone *drone) {
    drone->isFlying = 0;
    drone->altitude = 0;
    printf("Drone has landed.\n");
}

void stopDrone(Drone *drone) {
    printf("Emergency stop activated. Landing now...\n");
    landDrone(drone);
}

void printInstructions() {
    printf("Drone Remote Control Commands:\n");
    printf("W - Fly Up\n");
    printf("S - Fly Down\n");
    printf("A - Turn Left\n");
    printf("D - Turn Right\n");
    printf("R - Start Drone\n");
    printf("L - Land Drone\n");
    printf("X - Emergency Stop\n");
    printf("Q - Quit\n");
}

int main() {
    Drone drone;
    char command[MAX_COMMAND_LENGTH];

    initializeDrone(&drone);
    printInstructions();

    while (1) {
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        char cmd = command[0];

        switch (cmd) {
            case FLY_UP:
                flyUp(&drone);
                break;
            case FLY_DOWN:
                flyDown(&drone);
                break;
            case TURN_LEFT:
                turnLeft(&drone);
                break;
            case TURN_RIGHT:
                turnRight(&drone);
                break;
            case START:
                startDrone(&drone);
                break;
            case LAND:
                landDrone(&drone);
                break;
            case STOP:
                stopDrone(&drone);
                break;
            case 'Q':
            case 'q':
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid command. Please try again.\n");
                printInstructions();
        }
    }

    return 0;
}