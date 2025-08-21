//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMAND_SIZE 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    char status[10];
} RemoteControlCar;

// Function to initialize the vehicle
void initializeCar(RemoteControlCar *car) {
    car->position.x = 0;
    car->position.y = 0;
    strcpy(car->status, "stopped");
}

// Function to display the current status and position of the vehicle
void displayStatus(RemoteControlCar *car) {
    printf("Car Status: %s\n", car->status);
    printf("Current Position: (%d, %d)\n", car->position.x, car->position.y);
}

// Function to move the car forward
void moveForward(RemoteControlCar *car) {
    car->position.y += 1; 
    strcpy(car->status, "moving");
}

// Function to move the car backward
void moveBackward(RemoteControlCar *car) {
    car->position.y -= 1;  
    strcpy(car->status, "moving");
}

// Function to move the car to the left
void moveLeft(RemoteControlCar *car) {
    car->position.x -= 1;  
    strcpy(car->status, "moving");
}

// Function to move the car to the right
void moveRight(RemoteControlCar *car) {
    car->position.x += 1;
    strcpy(car->status, "moving");
}

// Function to stop the car
void stopCar(RemoteControlCar *car) {
    strcpy(car->status, "stopped");
}

// Main function to drive the simulation
int main() {
    RemoteControlCar car;
    char command[MAX_COMMAND_SIZE];

    initializeCar(&car);
    displayStatus(&car);

    printf("Enter command (forward, backward, left, right, stop, exit): \n");

    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Removing newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation.\n");
            break;
        } else if (strcmp(command, "forward") == 0) {
            moveForward(&car);
        } else if (strcmp(command, "backward") == 0) {
            moveBackward(&car);
        } else if (strcmp(command, "left") == 0) {
            moveLeft(&car);
        } else if (strcmp(command, "right") == 0) {
            moveRight(&car);
        } else if (strcmp(command, "stop") == 0) {
            stopCar(&car);
        } else {
            printf("Invalid command. Try again.\n");
        }

        displayStatus(&car);    
    }

    return 0;
}