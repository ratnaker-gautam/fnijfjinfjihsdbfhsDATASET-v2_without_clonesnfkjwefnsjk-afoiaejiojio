//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Drone structure
typedef struct {
    char name[50];
    int altitude;
    int speed;
} Drone;

// Function prototypes
void takeOff(Drone *drone);
void land(Drone *drone);
void move(Drone *drone, const char *direction, int distance);
void displayStatus(const Drone *drone);
void showCommands();

int main() {
    Drone myDrone;
    strcpy(myDrone.name, "SkyExplorer");
    myDrone.altitude = 0;
    myDrone.speed = 0;

    printf("Welcome to the Drone Control System!\n");
    printf("Drone Name: %s\n", myDrone.name);
    
    showCommands();

    char command[50];
    while (1) {
        printf("\nEnter a command: ");
        scanf("%s", command);

        if (strcmp(command, "takeoff") == 0) {
            takeOff(&myDrone);
        } else if (strcmp(command, "land") == 0) {
            land(&myDrone);
        } else if (strcmp(command, "move") == 0) {
            char direction[10];
            int distance;
            printf("Enter direction (up, down, left, right, forward, backward): ");
            scanf("%s", direction);
            printf("Enter distance: ");
            scanf("%d", &distance);
            move(&myDrone, direction, distance);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&myDrone);
        } else if (strcmp(command, "help") == 0) {
            showCommands();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Drone Control System. Safe flying!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' to see the list of commands.\n");
        }
    }

    return 0;
}

void takeOff(Drone *drone) {
    if (drone->altitude > 0) {
        printf("%s is already in the air at %d meters!\n", drone->name, drone->altitude);
    } else {
        drone->altitude = 5; // Taking off to 5 meters
        drone->speed = 10; // Setting initial speed
        printf("%s is taking off! Altitude: %d meters, Speed: %d m/s\n", drone->name, drone->altitude, drone->speed);
    }
}

void land(Drone *drone) {
    if (drone->altitude == 0) {
        printf("%s is already on the ground!\n", drone->name);
    } else {
        drone->altitude = 0; // Landing
        drone->speed = 0; // Stopping speed
        printf("%s is landing. Altitude: %d meters, Speed: %d m/s\n", drone->name, drone->altitude, drone->speed);
    }
}

void move(Drone *drone, const char *direction, int distance) {
    if (drone->altitude <= 0) {
        printf("%s is on the ground. Please take off first!\n", drone->name);
        return;
    }
    
    if (strcmp(direction, "up") == 0) {
        drone->altitude += distance;
        printf("%s is moving up! New altitude: %d meters\n", drone->name, drone->altitude);
    } else if (strcmp(direction, "down") == 0) {
        drone->altitude -= distance;
        if (drone->altitude < 0) drone->altitude = 0; // Prevent going below ground level
        printf("%s is moving down! New altitude: %d meters\n", drone->name, drone->altitude);
    } else {
        printf("%s is moving %s for %d meters!\n", drone->name, direction, distance);
    }
}

void displayStatus(const Drone *drone) {
    printf("\nDrone Status:\n");
    printf("Name: %s\n", drone->name);
    printf("Current Altitude: %d meters\n", drone->altitude);
    printf("Current Speed: %d m/s\n", drone->speed);
}

void showCommands() {
    printf("Available commands:\n");
    printf(" - takeoff : To takeoff the drone.\n");
    printf(" - land : To land the drone.\n");
    printf(" - move : To move the drone (up, down, left, right, forward, backward).\n");
    printf(" - status : To check the current status of the drone.\n");
    printf(" - help : To display this command list.\n");
    printf(" - exit : To exit the program.\n");
}