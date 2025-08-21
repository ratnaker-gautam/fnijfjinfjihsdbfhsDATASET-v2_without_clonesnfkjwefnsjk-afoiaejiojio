//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define COMMAND_BUFFER_SIZE 100

void takeoff() {
    printf("Drone is taking off...\n");
}

void land() {
    printf("Drone is landing...\n");
}

void moveForward() {
    printf("Drone is moving forward...\n");
}

void moveBackward() {
    printf("Drone is moving backward...\n");
}

void moveLeft() {
    printf("Drone is moving left...\n");
}

void moveRight() {
    printf("Drone is moving right...\n");
}

void displayMenu() {
    printf("\nDrone Remote Control Menu:\n");
    printf("1. Take Off\n");
    printf("2. Land\n");
    printf("3. Move Forward\n");
    printf("4. Move Backward\n");
    printf("5. Move Left\n");
    printf("6. Move Right\n");
    printf("7. Exit\n");
    printf("Please enter your command: ");
}

void executeCommand(int command) {
    switch (command) {
        case 1:
            takeoff();
            break;
        case 2:
            land();
            break;
        case 3:
            moveForward();
            break;
        case 4:
            moveBackward();
            break;
        case 5:
            moveLeft();
            break;
        case 6:
            moveRight();
            break;
        case 7:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid command. Please try again.\n");
            break;
    }
}

int main() {
    char commandBuffer[COMMAND_BUFFER_SIZE];

    printf("Welcome to the Drone Remote Control System!\n");

    while (1) {
        displayMenu();
        fgets(commandBuffer, COMMAND_BUFFER_SIZE, stdin);
        int command = atoi(commandBuffer);
        executeCommand(command);
        sleep(1); // Simulate a brief pause for better reading
    }

    return 0;
}