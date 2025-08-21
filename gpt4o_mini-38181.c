//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 100
#define DRONE_SPEED 10
#define DEFAULT_ALTITUDE 100

typedef struct {
    int altitude;
    int speed;
    char* status;
} Drone;

void initializeDrone(Drone* drone) {
    drone->altitude = DEFAULT_ALTITUDE;
    drone->speed = DRONE_SPEED;
    drone->status = "Idle";
}

void takeOff(Drone* drone) {
    drone->status = "Taking off";
    printf("Drone is taking off to %d meters...\n", drone->altitude);
    sleep(2);
    drone->status = "In Air";
}

void land(Drone* drone) {
    drone->status = "Landing";
    printf("Drone is landing...\n");
    sleep(2);
    drone->status = "Idle";
    printf("Drone has landed safely.\n");
}

void ascend(Drone* drone, int height) {
    drone->altitude += height;
    printf("Drone ascending to %d meters...\n", drone->altitude);
    sleep(1);
}

void descend(Drone* drone, int height) {
    if (drone->altitude - height < 0) {
        printf("Can't descend below ground level!\n");
        return;
    }
    drone->altitude -= height;
    printf("Drone descending to %d meters...\n", drone->altitude);
    sleep(1);
}

void moveForward(Drone* drone) {
    printf("Drone moving forward at speed %d...\n", drone->speed);
    sleep(1);
}

void moveBackward(Drone* drone) {
    printf("Drone moving backward at speed %d...\n", drone->speed);
    sleep(1);
}

void rotate(Drone* drone, const char* direction) {
    printf("Drone rotating to %s...\n", direction);
    sleep(1);
}

void displayStatus(Drone* drone) {
    printf("\nDrone Status:\n");
    printf("- Altitude: %d meters\n", drone->altitude);
    printf("- Speed: %d\n", drone->speed);
    printf("- Current Status: %s\n", drone->status);
}

int main() {
    Drone myDrone;
    initializeDrone(&myDrone);

    char command[MAX_COMMAND_LENGTH];

    while (1) {
        printf("\nDrone Remote Control\n");
        printf("Available commands:\n");
        printf("1. takeoff\n2. land\n3. ascend <height>\n4. descend <height>\n5. forward\n6. backward\n7. rotate <left/right>\n8. status\n9. exit\n");
        printf("Enter your command: ");
        
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strncmp(command, "ascend", 6) == 0) {
            int height = atoi(command + 7);
            ascend(&myDrone, height);
        } else if (strncmp(command, "descend", 7) == 0) {
            int height = atoi(command + 8);
            descend(&myDrone, height);
        } else if (strcmp(command, "forward") == 0) {
            moveForward(&myDrone);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&myDrone);
        } else if (strncmp(command, "rotate", 6) == 0) {
            rotate(&myDrone, command + 7);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting Drone control...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}