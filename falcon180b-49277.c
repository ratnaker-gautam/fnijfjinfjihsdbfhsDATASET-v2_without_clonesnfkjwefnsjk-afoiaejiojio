//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COMMANDS 20
#define MAX_COMMAND_LENGTH 20

// Structure for storing commands
typedef struct {
    char command[MAX_COMMAND_LENGTH];
    void (*function)();
} Command;

// Function prototypes
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stop();

// Array of commands
Command commands[MAX_COMMANDS] = {
    {"forward", moveForward},
    {"backward", moveBackward},
    {"left", turnLeft},
    {"right", turnRight},
    {"stop", stop}
};

// Number of commands
int numCommands = sizeof(commands) / sizeof(Command);

int main() {
    char input[MAX_COMMAND_LENGTH];
    int i;

    // Print list of commands
    printf("Commands:\n");
    for (i = 0; i < numCommands; i++) {
        printf("%s\n", commands[i].command);
    }

    // Read input and execute commands
    while (1) {
        printf("Enter command: ");
        scanf("%s", input);

        // Find matching command
        for (i = 0; i < numCommands; i++) {
            if (strcmp(input, commands[i].command) == 0) {
                // Execute function
                commands[i].function();
                break;
            }
        }

        // Command not found
        if (i == numCommands) {
            printf("Invalid command.\n");
        }
    }

    return 0;
}

// Function to move the vehicle forward
void moveForward() {
    printf("Vehicle is moving forward.\n");
}

// Function to move the vehicle backward
void moveBackward() {
    printf("Vehicle is moving backward.\n");
}

// Function to turn the vehicle left
void turnLeft() {
    printf("Vehicle is turning left.\n");
}

// Function to turn the vehicle right
void turnRight() {
    printf("Vehicle is turning right.\n");
}

// Function to stop the vehicle
void stop() {
    printf("Vehicle has stopped.\n");
}