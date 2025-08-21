//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BATTERY 100
#define MIN_BATTERY 0

typedef enum {
    OFF,
    TAKEOFF,
    IN_FLIGHT,
    LANDING
} DroneStatus;

typedef struct {
    int x;
    int y;
    int z;
    int battery;
    DroneStatus status;
} Drone;

void initialize_drone(Drone *drone) {
    drone->x = 0;
    drone->y = 0;
    drone->z = 0;
    drone->battery = MAX_BATTERY;
    drone->status = OFF;
}

void take_off(Drone *drone) {
    if (drone->status == OFF) {
        drone->status = TAKEOFF;
        printf("Drone is taking off...\n");
        drone->battery -= 10; // lose some battery
        drone->z = 10; // ascend to 10 meters
        drone->status = IN_FLIGHT;
        printf("Drone is now in flight at height: %d meters\n", drone->z);
    } else {
        printf("Drone is already in flight or landing!\n");
    }
}

void land(Drone *drone) {
    if (drone->status == IN_FLIGHT) {
        printf("Drone is landing...\n");
        drone->z = 0; // make the drone land
        drone->status = LANDING;
        drone->battery -= 5; // lose some battery during landing
        drone->status = OFF;
        printf("Drone landed safely!\n");
    } else {
        printf("Drone is not in flight!\n");
    }
}

void move(Drone *drone, char direction) {
    if (drone->status == IN_FLIGHT) {
        switch (direction) {
            case 'u': drone->z += 1; break; // move up
            case 'd': drone->z -= 1; break; // move down
            case 'l': drone->x -= 1; break; // move left
            case 'r': drone->x += 1; break; // move right
            default: printf("Invalid direction! Use 'u', 'd', 'l', 'r'.\n"); return;
        }
        printf("Drone moved to position: (%d, %d, %d)\n", drone->x, drone->y, drone->z);
        drone->battery -= 2; // lose battery while moving
    } else {
        printf("You need to take off first!\n");
    }
}

void check_status(Drone *drone) {
    printf("Current Status of the Drone:\n");
    printf("Position: (%d, %d, %d) meters\n", drone->x, drone->y, drone->z);
    printf("Battery Level: %d%%\n", drone->battery);
    printf("Status: %s\n", drone->status == OFF ? "OFF" :
                       drone->status == TAKEOFF ? "TAKING OFF" :
                       drone->status == IN_FLIGHT ? "IN FLIGHT" : "LANDING");
}

int main() {
    Drone myDrone;
    char command[10];

    initialize_drone(&myDrone);
    printf("Welcome to the Drone Remote Control Simulator!\n");

    while (1) {
        printf("\nEnter command (takeoff, land, move [udlr], check, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "takeoff") == 0) {
            take_off(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strncmp(command, "move ", 5) == 0) {
            move(&myDrone, command[5]);
        } else if (strcmp(command, "check") == 0) {
            check_status(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulator. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }

        if (myDrone.battery <= MIN_BATTERY) {
            printf("Battery is dead! The drone is landing...\n");
            land(&myDrone);
            break;
        }
    }

    return 0;
}