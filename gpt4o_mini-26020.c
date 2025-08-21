//GPT-4o-mini DATASET v1.0 Category: Drone Remote Control ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_COMMAND_LENGTH 100
#define COMMAND_LIST_SIZE 5

// Function prototypes
void printCommands();
void takeOff();
void land();
void moveForward();
void moveBackward();
void rotateLeft();
void rotateRight();

// Main function
int main() {
    char command[MAX_COMMAND_LENGTH];
    int running = 1;

    printf("Drone Remote Control Interface\n");
    printf("Type 'help' to see the commands.\n");

    while (running) {
        printf("\nEnter command: ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        // Process command
        if (strcmp(command, "help") == 0) {
            printCommands();
        } else if (strcmp(command, "takeoff") == 0) {
            takeOff();
        } else if (strcmp(command, "land") == 0) {
            land();
        } else if (strcmp(command, "forward") == 0) {
            moveForward();
        } else if (strcmp(command, "backward") == 0) {
            moveBackward();
        } else if (strcmp(command, "rotate left") == 0) {
            rotateLeft();
        } else if (strcmp(command, "rotate right") == 0) {
            rotateRight();
        } else if (strcmp(command, "exit") == 0) {
            running = 0;
            printf("Exiting Drone Remote Control\n");
        } else {
            printf("Unknown command: '%s'. Type 'help' for a list of available commands.\n", command);
        }
    }

    return 0;
}

// Function to print available commands
void printCommands() {
    printf("\nAvailable commands:\n");
    printf("  takeoff         - Makes the drone take off.\n");
    printf("  land            - Makes the drone land.\n");
    printf("  forward         - Moves the drone forward.\n");
    printf("  backward        - Moves the drone backward.\n");
    printf("  rotate left     - Rotates the drone to the left.\n");
    printf("  rotate right    - Rotates the drone to the right.\n");
    printf("  help            - Show this command list.\n");
    printf("  exit            - Exit the remote control program.\n");
}

// Function to simulate drone takeoff
void takeOff() {
    printf("Drone is taking off...\n");
    sleep(2); // Simulate time to take off
    printf("Drone is now in the air!\n");
}

// Function to simulate drone landing
void land() {
    printf("Drone is landing...\n");
    sleep(2); // Simulate time to land
    printf("Drone has landed safely.\n");
}

// Function to simulate moving forward
void moveForward() {
    printf("Drone is moving forward...\n");
    sleep(1); // Simulate time to move forward
    printf("Drone has moved forward.\n");
}

// Function to simulate moving backward
void moveBackward() {
    printf("Drone is moving backward...\n");
    sleep(1); // Simulate time to move backward
    printf("Drone has moved backward.\n");
}

// Function to simulate rotating left
void rotateLeft() {
    printf("Drone is rotating left...\n");
    sleep(1); // Simulate time to rotate left
    printf("Drone has rotated left.\n");
}

// Function to simulate rotating right
void rotateRight() {
    printf("Drone is rotating right...\n");
    sleep(1); // Simulate time to rotate right
    printf("Drone has rotated right.\n");
}