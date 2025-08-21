//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50
#define DRONE_ALTITUDE_INCREMENT 100
#define DRONE_MAX_ALTITUDE 1000

typedef struct {
    int altitude;
    int speed;
    char direction[20];
} Drone;

void initializeDrone(Drone *drone) {
    drone->altitude = 0;
    drone->speed = 0;
    strcpy(drone->direction, "Stationary");
    printf("Drone initialized! Ready for takeoff!\n");
}

void takeOff(Drone *drone) {
    if (drone->altitude == 0) {
        drone->altitude += DRONE_ALTITUDE_INCREMENT;
        printf("🚀 Drone taking off! Altitude: %d meters\n", drone->altitude);
    } else {
        printf("🛑 Drone is already in the air at %d meters!\\n", drone->altitude);
    }
}

void land(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude = 0;
        printf("🛬 Drone has landed safely!\n");
    } else {
        printf("🛑 Drone is already on the ground!\n");
    }
}

void ascend(Drone *drone) {
    if (drone->altitude + DRONE_ALTITUDE_INCREMENT <= DRONE_MAX_ALTITUDE) {
        drone->altitude += DRONE_ALTITUDE_INCREMENT;
        printf("⬆️ Ascending! New altitude: %d meters\n", drone->altitude);
    } else {
        printf("🛑 Maximum altitude reached! Can't ascend further!\n");
    }
}

void descend(Drone *drone) {
    if (drone->altitude > 0) {
        drone->altitude -= DRONE_ALTITUDE_INCREMENT;
        if (drone->altitude < 0) drone->altitude = 0;
        printf("⬇️ Descending! New altitude: %d meters\n", drone->altitude);
    } else {
        printf("🛑 Can't descend! The drone is already on the ground!\n");
    }
}

void setSpeed(Drone *drone, int speed) {
    drone->speed = speed;
    printf("⚡ Drone speed set to %d m/s\n", drone->speed);
}

void changeDirection(Drone *drone, const char *newDirection) {
    strcpy(drone->direction, newDirection);
    printf("🧭 Direction changed to: %s\n", drone->direction);
}

void displayDroneStatus(Drone *drone) {
    printf("\n--- Drone Status ---\n");
    printf("Altitude: %d meters\n", drone->altitude);
    printf("Speed: %d m/s\n", drone->speed);
    printf("Direction: %s\n", drone->direction);
    printf("---------------------\n\n");
}

int main() {
    Drone myDrone;
    char command[MAX_COMMAND_LENGTH];
    
    initializeDrone(&myDrone);
    
    while (1) {
        printf("Enter command (takeoff, land, ascend, descend, speed <value>, direction <value>, status, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strcmp(command, "ascend") == 0) {
            ascend(&myDrone);
        } else if (strcmp(command, "descend") == 0) {
            descend(&myDrone);
        } else if (strncmp(command, "speed ", 6) == 0) {
            int speed = atoi(command + 6);
            setSpeed(&myDrone, speed);
        } else if (strncmp(command, "direction ", 10) == 0) {
            changeDirection(&myDrone, command + 10);
        } else if (strcmp(command, "status") == 0) {
            displayDroneStatus(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("🚀 Closing drone control. Safe flying!\n");
            break;
        } else {
            printf("🛑 Invalid command! Please try again.\n");
        }
        sleep(1); // Let’s take a break to enjoy the flying experience!
    }
    
    return 0;
}