//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_COMMAND_LENGTH 50

// Function Prototypes
void takeoff();
void land();
void moveForward();
void moveBackward();
void moveLeft();
void moveRight();
void showHelp();

// Main Function
int main() {
    char command[MAX_COMMAND_LENGTH];

    printf("Drone Remote Control - Linux Edition\n");
    printf("Type 'help' for a list of commands.\n");

    // Main command loop
    while (1) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strcmp(command, "takeoff") == 0) {
            takeoff();
        } else if (strcmp(command, "land") == 0) {
            land();
        } else if (strcmp(command, "forward") == 0) {
            moveForward();
        } else if (strcmp(command, "backward") == 0) {
            moveBackward();
        } else if (strcmp(command, "left") == 0) {
            moveLeft();
        } else if (strcmp(command, "right") == 0) {
            moveRight();
        } else if (strcmp(command, "help") == 0) {
            showHelp();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting remote control. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for assistance.\n");
        }
    }
    
    return 0;
}

// Function Implementations
void takeoff() {
    printf("Drone is taking off...\n");
    sleep(2);
    printf("Drone has taken off successfully!\n");
}

void land() {
    printf("Drone is landing...\n");
    sleep(2);
    printf("Drone has landed successfully!\n");
}

void moveForward() {
    printf("Drone is moving forward...\n");
    sleep(1);
    printf("Drone has moved forward!\n");
}

void moveBackward() {
    printf("Drone is moving backward...\n");
    sleep(1);
    printf("Drone has moved backward!\n");
}

void moveLeft() {
    printf("Drone is moving left...\n");
    sleep(1);
    printf("Drone has moved left!\n");
}

void moveRight() {
    printf("Drone is moving right...\n");
    sleep(1);
    printf("Drone has moved right!\n");
}

void showHelp() {
    printf("Available commands:\n");
    printf("  takeoff  - Make the drone take off\n");
    printf("  land     - Land the drone\n");
    printf("  forward   - Move the drone forward\n");
    printf("  backward  - Move the drone backward\n");
    printf("  left      - Move the drone left\n");
    printf("  right     - Move the drone right\n");
    printf("  help      - Show this help message\n");
    printf("  exit      - Exit the remote control program\n");
}