//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

// Drone status
typedef struct {
    int altitude;
    int x;
    int y;
    int flying;
} Drone;

// Function declarations
void initializeDrone(Drone* drone);
void takeOff(Drone* drone);
void land(Drone* drone);
void moveForward(Drone* drone);
void moveBackward(Drone* drone);
void moveLeft(Drone* drone);
void moveRight(Drone* drone);
void displayStatus(Drone* drone);
void displayMenu();

int main() {
    Drone drone;
    char command[BUFFER_SIZE];

    initializeDrone(&drone);

    while (1) {
        displayMenu();
        printf("Enter command: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "take off") == 0) {
            takeOff(&drone);
        } else if (strcmp(command, "land") == 0) {
            land(&drone);
        } else if (strcmp(command, "move forward") == 0) {
            moveForward(&drone);
        } else if (strcmp(command, "move backward") == 0) {
            moveBackward(&drone);
        } else if (strcmp(command, "move left") == 0) {
            moveLeft(&drone);
        } else if (strcmp(command, "move right") == 0) {
            moveRight(&drone);
        } else if (strcmp(command, "status") == 0) {
            displayStatus(&drone);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}

void initializeDrone(Drone* drone) {
    drone->altitude = 0;
    drone->x = 0;
    drone->y = 0;
    drone->flying = 0;
    printf("Drone initialized.\n");
}

void takeOff(Drone* drone) {
    if (drone->flying) {
        printf("Drone is already flying!\n");
    } else {
        drone->altitude = 100; // Set a default takeoff altitude
        drone->flying = 1;
        printf("Drone has taken off!\n");
    }
}

void land(Drone* drone) {
    if (!drone->flying) {
        printf("Drone is already on the ground!\n");
    } else {
        drone->altitude = 0;
        drone->flying = 0;
        printf("Drone has landed.\n");
    }
}

void moveForward(Drone* drone) {
    if (drone->flying) {
        drone->y += 10; // Move 10 units forward
        printf("Drone moved forward. New position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be flying to move!\n");
    }
}

void moveBackward(Drone* drone) {
    if (drone->flying) {
        drone->y -= 10; // Move 10 units backward
        printf("Drone moved backward. New position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be flying to move!\n");
    }
}

void moveLeft(Drone* drone) {
    if (drone->flying) {
        drone->x -= 10; // Move 10 units left
        printf("Drone moved left. New position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be flying to move!\n");
    }
}

void moveRight(Drone* drone) {
    if (drone->flying) {
        drone->x += 10; // Move 10 units right
        printf("Drone moved right. New position: (%d, %d)\n", drone->x, drone->y);
    } else {
        printf("Drone must be flying to move!\n");
    }
}

void displayStatus(Drone* drone) {
    printf("Drone Status:\n");
    printf("Altitude: %d\n", drone->altitude);
    printf("Position: (%d, %d)\n", drone->x, drone->y);
    printf("Flying: %s\n", drone->flying ? "Yes" : "No");
}

void displayMenu() {
    printf("\n--- Drone Control Menu ---\n");
    printf("1. take off\n");
    printf("2. land\n");
    printf("3. move forward\n");
    printf("4. move backward\n");
    printf("5. move left\n");
    printf("6. move right\n");
    printf("7. status\n");
    printf("8. exit\n");
}