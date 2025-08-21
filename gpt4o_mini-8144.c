//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define MAX_SPEED 100
#define MIN_SPEED 0
#define MIN_TURN -180
#define MAX_TURN 180
#define STARTING_SPEED 0
#define STARTING_TURN 0

typedef struct {
    int speed;
    int direction; // degrees: 0 for forward, -180 for backward
    char name[50];
} RemoteControlVehicle;

void initializeVehicle(RemoteControlVehicle *vehicle, const char *name) {
    vehicle->speed = STARTING_SPEED;
    vehicle->direction = STARTING_TURN;
    strncpy(vehicle->name, name, sizeof(vehicle->name) - 1);
    vehicle->name[sizeof(vehicle->name) - 1] = '\0'; // null-terminate
}

void displayStatus(RemoteControlVehicle *vehicle) {
    printf("Vehicle Name: %s\n", vehicle->name);
    printf("Current Speed: %d\n", vehicle->speed);
    printf("Current Direction: %d degrees\n", vehicle->direction);
    printf("-----------------------------\n");
}

void changeSpeed(RemoteControlVehicle *vehicle, int speedChange) {
    vehicle->speed += speedChange;
    if (vehicle->speed > MAX_SPEED)
        vehicle->speed = MAX_SPEED;
    if (vehicle->speed < MIN_SPEED)
        vehicle->speed = MIN_SPEED;
}

void changeDirection(RemoteControlVehicle *vehicle, int turnChange) {
    vehicle->direction += turnChange;
    if (vehicle->direction > MAX_TURN)
        vehicle->direction = MAX_TURN;
    if (vehicle->direction < MIN_TURN)
        vehicle->direction = MIN_TURN;
}

void simulateMovement(RemoteControlVehicle *vehicle) {
    int distance = vehicle->speed / 10; // Example logic for distance
    printf("%s is moving ", vehicle->name);
    if (vehicle->direction == 0) {
        printf("forward for %d units.\n", distance);
    } else if (vehicle->direction > 0) {
        printf("turning right %d degrees and moving forward for %d units.\n", vehicle->direction, distance);
    } else {
        printf("turning left %d degrees and moving forward for %d units.\n", -vehicle->direction, distance);
    }
}

int main() {
    RemoteControlVehicle car;
    initializeVehicle(&car, "Robo Racer");

    char command[50];
    srand(time(NULL));

    while (1) {
        displayStatus(&car);
        printf("Enter command (speed up, speed down, turn left, turn right, move, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "speed up") == 0) {
            changeSpeed(&car, 10);
        } else if (strcmp(command, "speed down") == 0) {
            changeSpeed(&car, -10);
        } else if (strcmp(command, "turn left") == 0) {
            changeDirection(&car, -15);
        } else if (strcmp(command, "turn right") == 0) {
            changeDirection(&car, 15);
        } else if (strcmp(command, "move") == 0) {
            simulateMovement(&car);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting simulation.\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }

        sleep(1); // Simulate time delay for each loop
    }
    
    return 0;
}