//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_VEHICLES 10
#define COMMAND_SIZE 50

typedef struct {
    int id;
    char name[20];
    int posX;
    int posY;
    int speed;
    int direction; // 0: North, 1: East, 2: South, 3: West
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicleCount = 0;

void initVehicle(int id, const char *name) {
    vehicles[id].id = id;
    strncpy(vehicles[id].name, name, sizeof(vehicles[id].name) - 1);
    vehicles[id].posX = 0;
    vehicles[id].posY = 0;
    vehicles[id].speed = 0;
    vehicles[id].direction = 0; // North
}

void moveVehicle(int id) {
    switch(vehicles[id].direction) {
        case 0: vehicles[id].posY += vehicles[id].speed; break; // North
        case 1: vehicles[id].posX += vehicles[id].speed; break; // East
        case 2: vehicles[id].posY -= vehicles[id].speed; break; // South
        case 3: vehicles[id].posX -= vehicles[id].speed; break; // West
    }
}

void turnVehicle(int id, int direction) {
    vehicles[id].direction = direction % 4; // Ensure direction is between 0 and 3
}

void displayStatus(int id) {
    printf("Vehicle %s (ID: %d)\n", vehicles[id].name, vehicles[id].id);
    printf("Position: (%d, %d)\n", vehicles[id].posX, vehicles[id].posY);
    printf("Speed: %d | Direction: %d\n\n", vehicles[id].speed, vehicles[id].direction);
}

void honkVehicle(int id) {
    printf("Vehicle %s honked the horn! Beep Beep!\n", vehicles[id].name);
}

int main() {
    char command[COMMAND_SIZE];
    int currentVehicle = 0;

    // Initialize vehicles
    initVehicle(0, "Rover");
    initVehicle(1, "Thunder");
    vehicleCount = 2;

    printf("Remote Control Vehicle Simulation!\n");
    printf("Type a command to control the vehicle or 'exit' to quit.\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strcmp(command, "status") == 0) {
            displayStatus(currentVehicle);
        } else if (strcmp(command, "move") == 0) {
            printf("Enter speed: ");
            int speed;
            scanf("%d", &speed);
            getchar(); // Clear newline from buffer
            vehicles[currentVehicle].speed = speed;
            moveVehicle(currentVehicle);
        } else if (strcmp(command, "stop") == 0) {
            vehicles[currentVehicle].speed = 0;
            printf("Vehicle stopped.\n");
        } else if (strcmp(command, "turn left") == 0) {
            turnVehicle(currentVehicle, (vehicles[currentVehicle].direction + 3) % 4);
            printf("Turned left.\n");
        } else if (strcmp(command, "turn right") == 0) {
            turnVehicle(currentVehicle, (vehicles[currentVehicle].direction + 1) % 4);
            printf("Turned right.\n");
        } else if (strcmp(command, "honk") == 0) {
            honkVehicle(currentVehicle);
        } else if (strcmp(command, "next") == 0) {
            currentVehicle = (currentVehicle + 1) % vehicleCount;
            printf("Switched to vehicle %s.\n", vehicles[currentVehicle].name);
        } else {
            printf("Unknown command: %s\n", command);
        }

        sleep(1); // Adding a delay to simulate real control
    }

    printf("Simulation ended.\n");
    return 0;
}