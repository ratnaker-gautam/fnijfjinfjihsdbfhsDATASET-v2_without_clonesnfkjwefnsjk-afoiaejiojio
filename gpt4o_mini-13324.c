//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define COMMAND_SIZE 50
#define NAME_SIZE 50

typedef struct {
    char name[NAME_SIZE];
    int battery;
    bool isFlying;
    float altitude;
    float speed;
} Drone;

void initializeDrone(Drone *drone, const char *name) {
    strncpy(drone->name, name, NAME_SIZE);
    drone->battery = 100; // battery percentage
    drone->isFlying = false;
    drone->altitude = 0.0;
    drone->speed = 0.0;
}

void takeOff(Drone *drone) {
    if (drone->battery <= 0) {
        printf("Battery too low to take off!\n");
        return;
    }
    drone->isFlying = true;
    drone->altitude = 10.0; // initial altitude
    drone->speed = 5.0; // initial speed
    printf("%s has taken off!\n", drone->name);
}

void land(Drone *drone) {
    if (!drone->isFlying) {
        printf("%s is already on the ground.\n", drone->name);
        return;
    }
    drone->isFlying = false;
    drone->altitude = 0.0;
    drone->speed = 0.0;
    printf("%s has landed safely.\n", drone->name);
}

void increaseAltitude(Drone *drone, float increment) {
    if (!drone->isFlying) {
        printf("%s needs to take off before adjusting altitude.\n", drone->name);
        return;
    }
    if (drone->battery <= 10) {
        printf("Battery too low to increase altitude!\n");
        return;
    }
    drone->altitude += increment;
    drone->battery -= 10; // usage of battery to gain altitude
    printf("%s increased altitude to %.2f meters. Battery: %d%%.\n", drone->name, drone->altitude, drone->battery);
}

void reduceAltitude(Drone *drone, float decrement) {
    if (!drone->isFlying) {
        printf("%s needs to take off before adjusting altitude.\n", drone->name);
        return;
    }
    if (drone->altitude - decrement < 0) {
        printf("Altitude cannot go below ground level!\n");
        return;
    }
    drone->altitude -= decrement;
    printf("%s decreased altitude to %.2f meters.\n", drone->name, drone->altitude);
}

void displayStatus(const Drone *drone) {
    printf("\nDrone Status:\n");
    printf("Name: %s\n", drone->name);
    printf("Battery: %d%%\n", drone->battery);
    printf("Status: %s\n", drone->isFlying ? "Flying" : "Grounded");
    printf("Altitude: %.2f meters\n", drone->altitude);
    printf("Speed: %.2f m/s\n", drone->speed);
}

void signalHandler(int sig) {
    if (sig == SIGINT) {
        printf("\nShutting down the drone control program safely.\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signalHandler);
    
    Drone myDrone;
    initializeDrone(&myDrone, "SkyRider");

    char command[COMMAND_SIZE];

    while (true) {
        printf("\nEnter command (takeoff, land, increase <value>, decrease <value>, status, exit): ");
        fgets(command, COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Removing trailing newline

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strncmp(command, "increase ", 9) == 0) {
            float increment = atof(command + 9);
            increaseAltitude(&myDrone, increment);
        } else if (strncmp(command, "decrease ", 9) == 0) {
            float decrement = atof(command + 9);
            reduceAltitude(&myDrone, decrement);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the drone control program.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}