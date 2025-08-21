//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_DRONES 10

typedef struct {
    char name[30];
    int altitude;
    int speed;
    int status; // 0 for landed, 1 for in-flight
} Drone;

Drone droneFleet[MAX_DRONES];
int droneCount = 0;

void initializeDrone(Drone* drone, const char* name) {
    strcpy(drone->name, name);
    drone->altitude = 0;
    drone->speed = 0;
    drone->status = 0; // Landed
}

void addDrone(const char* name) {
    if (droneCount < MAX_DRONES) {
        initializeDrone(&droneFleet[droneCount], name);
        droneCount++;
        printf("Drone %s added to the fleet.\n", name);
    } else {
        printf("Drone fleet is full!\n");
    }
}

void takeOff(Drone* drone) {
    if (drone->status == 0) {
        drone->altitude = 10; // 10 meters
        drone->speed = 5; // 5 m/s
        drone->status = 1; // In-flight
        printf("Drone %s taking off!\n", drone->name);
    } else {
        printf("Drone %s is already in-flight!\n", drone->name);
    }
}

void land(Drone* drone) {
    if (drone->status == 1) {
        drone->altitude = 0; // Landed
        drone->speed = 0; // Stopped
        drone->status = 0; // Landed
        printf("Drone %s has landed.\n", drone->name);
    } else {
        printf("Drone %s is already on the ground!\n", drone->name);
    }
}

void setAltitude(Drone* drone, int altitude) {
    if (drone->status == 1) {
        drone->altitude = altitude;
        printf("Drone %s altitude set to %d meters.\n", drone->name, altitude);
    } else {
        printf("Drone %s must be in-flight to change altitude!\n", drone->name);
    }
}

void setSpeed(Drone* drone, int speed) {
    if (drone->status == 1) {
        drone->speed = speed;
        printf("Drone %s speed set to %d m/s.\n", drone->name, speed);
    } else {
        printf("Drone %s must be in-flight to change speed!\n", drone->name);
    }
}

void printDroneStatus(Drone* drone) {
    const char* statusStr = drone->status == 0 ? "Landed" : "In-flight";
    printf("Status of Drone %s: Altitude: %d meters, Speed: %d m/s, Status: %s\n",
           drone->name, drone->altitude, drone->speed, statusStr);
}

void commandDrone(Drone* drone, const char* command) {
    if (strcmp(command, "takeoff") == 0) {
        takeOff(drone);
    } else if (strcmp(command, "land") == 0) {
        land(drone);
    } else if (strncmp(command, "altitude ", 9) == 0) {
        int altitude = atoi(command + 9);
        setAltitude(drone, altitude);
    } else if (strncmp(command, "speed ", 6) == 0) {
        int speed = atoi(command + 6);
        setSpeed(drone, speed);
    } else if (strcmp(command, "status") == 0) {
        printDroneStatus(drone);
    } else {
        printf("Unknown command: %s\n", command);
    }
}

void showMenu() {
    printf("\n--------- Drone Control Menu ---------\n");
    printf("Available commands:\n");
    printf("1. takeoff\n");
    printf("2. land\n");
    printf("3. altitude <value>\n");
    printf("4. speed <value>\n");
    printf("5. status\n");
    printf("6. exit\n");
    printf("Enter command: ");
}

int main() {
    addDrone("Zephyr");
    addDrone("Hawkeye");
    addDrone("Falcon");

    char command[MAX_COMMAND_LENGTH];
    
    while (1) {
        showMenu();
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';  // Remove newline character
       
        if (strcmp(command, "exit") == 0) {
            break;
        }
        
        for (int i = 0; i < droneCount; i++) {
            printf("\nControlling Drone %s:\n", droneFleet[i].name);
            commandDrone(&droneFleet[i], command);
        }
    }

    printf("Shutting down the drone control program. Fly safe!\n");
    return 0;
}