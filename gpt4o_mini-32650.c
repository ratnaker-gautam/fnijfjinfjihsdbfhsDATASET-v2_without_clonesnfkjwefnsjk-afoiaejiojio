//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_COMMAND_LENGTH 100
#define MAX_FUEL 100
#define TARGET_AREA "Ruined_City"
#define DRONE_NAME "Rover"

typedef enum {
    STATUS_IDLE,
    STATUS_FLYING,
    STATUS_LAND,
    STATUS_CRASHED,
    STATUS_RECHARGING,
} DroneStatus;

typedef struct {
    char name[20];
    int fuel;
    DroneStatus status;
    int altitude;
} Drone;

void initializeDrone(Drone *drone) {
    strcpy(drone->name, DRONE_NAME);
    drone->fuel = MAX_FUEL;
    drone->status = STATUS_IDLE;
    drone->altitude = 0;
}

void displayStatus(Drone *drone) {
    printf("Drone: %s\n", drone->name);
    printf("Fuel: %d\n", drone->fuel);
    printf("Status: %s\n", drone->status == STATUS_IDLE ? "Idle" :
                         drone->status == STATUS_FLYING ? "Flying" :
                         drone->status == STATUS_LAND ? "Landing" :
                         drone->status == STATUS_CRASHED ? "Crashed" :
                         drone->status == STATUS_RECHARGING ? "Recharging" : "Unknown");
    printf("Altitude: %d\n\n", drone->altitude);
}

void fly(Drone *drone, int height) {
    if (drone->fuel <= 0) {
        printf("Insufficient fuel to fly!\n");
        return;
    }
    drone->altitude += height;
    drone->fuel -= height / 10; // Fuel consumption based on height
    drone->status = STATUS_FLYING;
    printf("%s ascended to %d feet.\n", drone->name, drone->altitude);
}

void land(Drone *drone) {
    if (drone->altitude == 0) {
        printf("%s is already on the ground.\n", drone->name);
        return;
    }
    drone->altitude = 0;
    drone->status = STATUS_LAND;
    printf("%s has landed safely.\n", drone->name);
}

void crash(Drone *drone) {
    drone->altitude = 0;
    drone->status = STATUS_CRASHED;
    printf("Emergency! %s has crashed!\n", drone->name);
}

void recharge(Drone *drone) {
    if (drone->fuel >= MAX_FUEL) {
        printf("%s is fully fueled.\n", drone->name);
        return;
    }
    drone->status = STATUS_RECHARGING;
    printf("Recharging %s...\n", drone->name);
    sleep(2); // Simulate some time passing during recharge
    drone->fuel = MAX_FUEL;
    drone->status = STATUS_IDLE;
    printf("%s fully recharged.\n", drone->name);
}

void mainMenu(Drone *drone) {
    char command[MAX_COMMAND_LENGTH];
    while (1) {
        printf("=== %s Control Center ===\n", drone->name);
        displayStatus(drone);
        printf("Commands: [fly <height>, land, crash, recharge, exit]\n");
        printf("Enter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        
        if (strncmp(command, "fly ", 4) == 0) {
            int height = atoi(command + 4);
            fly(drone, height);
        } else if (strcmp(command, "land") == 0) {
            land(drone);
        } else if (strcmp(command, "crash") == 0) {
            crash(drone);
        } else if (strcmp(command, "recharge") == 0) {
            recharge(drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Shutting down %s Control Center...\n", drone->name);
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }
}

int main() {
    printf("=== %s Drone Operations ===\n", DRONE_NAME);
    Drone myDrone;
    initializeDrone(&myDrone);
    mainMenu(&myDrone);
    return 0;
}