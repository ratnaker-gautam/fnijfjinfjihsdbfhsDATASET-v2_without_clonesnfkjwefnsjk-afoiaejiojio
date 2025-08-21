//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_VEHICLES 5
#define COMMAND_SIZE 10
#define MOVE_FORWARDS 'w'
#define MOVE_BACKWARDS 's'
#define TURN_LEFT 'a'
#define TURN_RIGHT 'd'
#define STOP 'x'

typedef struct {
    int id;
    float posX;
    float posY;
    float angle;
} Vehicle;

void initializeVehicles(Vehicle vehicles[], int count);
void displayStatus(const Vehicle vehicles[], int count);
void moveVehicle(Vehicle *vehicle, char command);
void executeCommand(Vehicle vehicles[], int count, char command);
void printInstructions();

int main() {
    Vehicle vehicles[MAX_VEHICLES];
    char command;

    initializeVehicles(vehicles, MAX_VEHICLES);
    printInstructions();

    while(1) {
        displayStatus(vehicles, MAX_VEHICLES);
        printf("Enter command: ");
        scanf(" %c", &command);
        if (command == STOP) {
            printf("Stopping all vehicles!\n");
            break;
        }
        executeCommand(vehicles, MAX_VEHICLES, command);
    }

    return 0;
}

void initializeVehicles(Vehicle vehicles[], int count) {
    for (int i = 0; i < count; i++) {
        vehicles[i].id = i + 1;
        vehicles[i].posX = (float)(rand() % 100);
        vehicles[i].posY = (float)(rand() % 100);
        vehicles[i].angle = 0.0;
    }
    printf("Vehicles Initialized!\n");
}

void displayStatus(const Vehicle vehicles[], int count) {
    printf("\n--- Vehicle Status ---\n");
    for (int i = 0; i < count; i++) {
        printf("Vehicle %d | Position: (%.2f, %.2f) | Angle: %.2f degrees\n",
               vehicles[i].id, vehicles[i].posX, vehicles[i].posY, vehicles[i].angle);
    }
    printf("----------------------\n");
}

void moveVehicle(Vehicle *vehicle, char command) {
    const float speed = 1.0;
    
    switch (command) {
        case MOVE_FORWARDS:
            vehicle->posX += speed * cos(vehicle->angle * (3.14159 / 180));
            vehicle->posY += speed * sin(vehicle->angle * (3.14159 / 180));
            break;
        case MOVE_BACKWARDS:
            vehicle->posX -= speed * cos(vehicle->angle * (3.14159 / 180));
            vehicle->posY -= speed * sin(vehicle->angle * (3.14159 / 180));
            break;
        case TURN_LEFT:
            vehicle->angle += 10.0; 
            if(vehicle->angle >= 360) vehicle->angle -= 360; 
            break;
        case TURN_RIGHT:
            vehicle->angle -= 10.0; 
            if(vehicle->angle < 0) vehicle->angle += 360; 
            break;
        default:
            printf("Invalid command!\n");
    }
}

void executeCommand(Vehicle vehicles[], int count, char command) {
    for (int i = 0; i < count; i++) {
        moveVehicle(&vehicles[i], command);
    }
}

void printInstructions() {
    printf("Control Instructions:\n");
    printf("w - Move Forwards\n");
    printf("s - Move Backwards\n");
    printf("a - Turn Left\n");
    printf("d - Turn Right\n");
    printf("x - Stop\n");
}