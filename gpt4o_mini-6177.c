//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <stdbool.h>

#define FORWARD 'w'
#define BACKWARD 's'
#define LEFT 'a'
#define RIGHT 'd'
#define STOP 'x'

// Function prototypes
void initializeRobot();
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopRobot();
void signalHandler(int sig);
bool checkMovementInput(char input);

volatile bool isRunning = true;

int main() {
    char command;
    
    // Register signal handler to handle graceful termination
    signal(SIGINT, signalHandler);
    
    printf("Robot Movement Control\n");
    printf("Commands:\n");
    printf("w - Move Forward\n");
    printf("s - Move Backward\n");
    printf("a - Turn Left\n");
    printf("d - Turn Right\n");
    printf("x - Stop Movement\n");
    printf("Press Ctrl+C to exit the program.\n");

    // Robot initialization
    initializeRobot();

    while (isRunning) {
        printf("Enter command: ");
        command = getchar();
        getchar(); // Consume newline character

        // Validate input and execute corresponding action
        if (checkMovementInput(command)) {
            switch (command) {
                case FORWARD:
                    moveForward();
                    break;
                case BACKWARD:
                    moveBackward();
                    break;
                case LEFT:
                    turnLeft();
                    break;
                case RIGHT:
                    turnRight();
                    break;
                case STOP:
                    stopRobot();
                    break;
                default:
                    printf("Invalid command!\n");
            }
        } else {
            printf("Command: '%c' is not recognized. Try again.\n", command);
        }
    }

    return 0;
}

// Initialize the robot (stub)
void initializeRobot() {
    printf("Initializing robot...\n");
    // Add initialization code for your robot
}

// Move the robot forward (stub)
void moveForward() {
    printf("Moving forward...\n");
    usleep(1000000); // Simulate action delay
}

// Move the robot backward (stub)
void moveBackward() {
    printf("Moving backward...\n");
    usleep(1000000); // Simulate action delay
}

// Turn the robot to the left (stub)
void turnLeft() {
    printf("Turning left...\n");
    usleep(1000000); // Simulate action delay
}

// Turn the robot to the right (stub)
void turnRight() {
    printf("Turning right...\n");
    usleep(1000000); // Simulate action delay
}

// Stop the robot (stub)
void stopRobot() {
    printf("Stopping movement...\n");
    usleep(500000); // Simulate action delay
}

// Signal handler for graceful termination
void signalHandler(int sig) {
    if (sig == SIGINT) {
        printf("\nReceived SIGINT. Exiting...\n");
        isRunning = false;
    }
}

// Check if movement input is valid
bool checkMovementInput(char input) {
    return (input == FORWARD || input == BACKWARD || input == LEFT || input == RIGHT || input == STOP);
}