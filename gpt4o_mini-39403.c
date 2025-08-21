//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char name[50];
} RCVehicle;

void initializeVehicle(RCVehicle *vehicle, const char *name) {
    vehicle->pos.x = 0;
    vehicle->pos.y = 0;
    strcpy(vehicle->name, name);
}

void moveForward(RCVehicle *vehicle) {
    vehicle->pos.y += 1;
}

void moveBackward(RCVehicle *vehicle) {
    vehicle->pos.y -= 1;
}

void moveLeft(RCVehicle *vehicle) {
    vehicle->pos.x -= 1;
}

void moveRight(RCVehicle *vehicle) {
    vehicle->pos.x += 1;
}

void displayPosition(RCVehicle *vehicle) {
    printf("%s is currently at position (%d, %d)\n", vehicle->name, vehicle->pos.x, vehicle->pos.y);
}

void showMenu() {
    printf("\nRemote Control Vehicle Simulation\n");
    printf("Commands:\n");
    printf("1. Move Forward\n");
    printf("2. Move Backward\n");
    printf("3. Move Left\n");
    printf("4. Move Right\n");
    printf("5. Show Current Position\n");
    printf("6. Exit\n");
}

int main() {
    RCVehicle myVehicle;
    char command[MAX_COMMAND_LENGTH];

    initializeVehicle(&myVehicle, "RC Car");

    while (1) {
        showMenu();
        printf("Enter your command (1-6): ");
        
        if (fgets(command, sizeof(command), stdin) == NULL) {
            printf("Error reading input. Please try again.\n");
            continue;
        }

        int cmd = atoi(command);
        switch (cmd) {
            case 1:
                moveForward(&myVehicle);
                printf("Moving forward...\n");
                break;
            case 2:
                moveBackward(&myVehicle);
                printf("Moving backward...\n");
                break;
            case 3:
                moveLeft(&myVehicle);
                printf("Moving left...\n");
                break;
            case 4:
                moveRight(&myVehicle);
                printf("Moving right...\n");
                break;
            case 5:
                displayPosition(&myVehicle);
                break;
            case 6:
                printf("Exiting...\n");
                exit(0);
                break;
            default:
                printf("Invalid command! Please enter a number between 1 and 6.\n");
        }
    }

    return 0;
}